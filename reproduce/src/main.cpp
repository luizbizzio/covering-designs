// covsearch: CPU search for covering designs C(v,k,t), t = 2 or 3.
// Subcommands: search, profile, selftest. Run without arguments for usage.
#include <atomic>
#include <chrono>
#include <cmath>
#include <csignal>
#include <ctime>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <thread>
#include "cover_state.hpp"
#include "repair.hpp"
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#endif

namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
static std::atomic<bool> gStop{false};
static void onSignal(int) { gStop = true; }

struct Options {
    std::map<std::string, std::vector<std::string>> kv;
    std::string line;
    static Options parse(int argc, char** argv, int from, const std::vector<std::string>& known) {
        Options o;
        for (int i = from; i < argc; ++i) {
            std::string a = argv[i];
            if (a.rfind("--", 0) != 0) throw std::runtime_error("unexpected argument " + a);
            a = a.substr(2);
            if (std::find(known.begin(), known.end(), a) == known.end()) throw std::runtime_error("unknown option --" + a);
            if (i + 1 >= argc) throw std::runtime_error("--" + a + " needs a value");
            o.kv[a].push_back(argv[++i]);
            o.line += " --" + a + " " + argv[i];
        }
        return o;
    }
    bool has(const std::string& k) const { return kv.count(k) > 0; }
    std::string s(const std::string& k, const std::string& d) const { return has(k) ? kv.at(k).back() : d; }
    double d(const std::string& k, double x) const { return has(k) ? std::stod(kv.at(k).back()) : x; }
    i64 i(const std::string& k, i64 x) const { return has(k) ? std::stoll(kv.at(k).back()) : x; }
    std::vector<std::string> list(const std::string& k) const { return has(k) ? kv.at(k) : std::vector<std::string>{}; }
};

static std::string utcNow() {
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y-%m-%dT%H:%M:%SZ", std::gmtime(&t));
    return buf;
}
static std::string jsonStr(const std::string& s) {
    std::string r = "\"";
    for (char c : s) { if (c == '"' || c == '\\') r += '\\'; r += (unsigned char)c < 32 ? ' ' : c; }
    return r + "\"";
}
static void writeAtomic(const fs::path& p, const std::string& data) {
    fs::path tmp = p;
    tmp += ".tmp";
    FILE* f = std::fopen(tmp.string().c_str(), "wb");
    if (!f) throw std::runtime_error("cannot write " + tmp.string());
    bool ok = std::fwrite(data.data(), 1, data.size(), f) == data.size();
    ok = std::fclose(f) == 0 && ok;
    if (!ok) throw std::runtime_error("short write to " + tmp.string());
    fs::rename(tmp, p);
}
static double peakMiB() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS m;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof m)) return m.PeakWorkingSetSize / 1048576.0;
#endif
    return 0;
}

struct Config {
    int v = 0, k = 0, t = 0, target = 0, start = 0;
    std::string algo = "wls", init = "child", dir;
    std::vector<Cover> children, parents;
    u64 seed = 1, maxSteps = 0, stall = 0, audit = 0;
    double seconds = 0, ckptSeconds = 60, reportSeconds = 60;
    int threads = 1, tenure = 7, kick = 3, pool = 8, wcap = 1 << 20;
    bool weights = true, localMin = false, resume = false, race = true;
    double noise = 0.05, t0 = 0.6, t1 = 0.2, reinit = 0.1, redrop = 0.45;
    u64 drift = 20000;
};

struct Shared {
    std::mutex mu;
    int bestBlocks = 1 << 30;
    FILE* log = nullptr;
    Clock::time_point begin;
    double elapsed() const { return std::chrono::duration<double>(Clock::now() - begin).count(); }
    void event(const std::string& json) {
        std::lock_guard<std::mutex> l(mu);
        if (log) { std::fprintf(log, "%s\n", json.c_str()); std::fflush(log); }
    }
};

// Flat binary (de)serialisation for checkpoints.
struct Blob {
    std::string s;
    size_t at = 0;
    template <class X> void put(const X& x) { static_assert(std::is_trivially_copyable_v<X>); s.append((const char*)&x, sizeof x); }
    template <class X> void get(X& x) {
        if (at + sizeof x > s.size()) throw std::runtime_error("truncated checkpoint");
        std::memcpy(&x, &s[at], sizeof x);
        at += sizeof x;
    }
    template <class X> void putv(const std::vector<X>& v) { put((u64)v.size()); s.append((const char*)v.data(), v.size() * sizeof(X)); }
    template <class X> void getv(std::vector<X>& v) {
        u64 n; get(n);
        if (n > (s.size() - at) / sizeof(X)) throw std::runtime_error("truncated checkpoint");
        v.resize(n);
        if (n) std::memcpy(v.data(), &s[at], n * sizeof(X));
        at += n * sizeof(X);
    }
};

template <int T>
struct Worker {
    const Config& cfg;
    Shared& sh;
    int id;
    State<T> st;
    std::vector<std::unique_ptr<State<T>>> parentStates;
    Rng rng;
    // everything below, plus st and rng, is checkpointed
    u64 step = 0, accepted = 0, lastImprove = 0, restarts = 0, cycle = 0;
    double usedSeconds = 0;
    double solvedAt = -1;         // wall time at which this worker reached the target (not checkpointed)
    u64 uncSum = 0;               // sum of the uncovered count over wls moves (statistics only)
    u64 uncN = 0;
    bool done = false;
    int solved = 1 << 30;         // smallest complete covering this worker found
    int aim = 0;                  // size currently attempted
    std::vector<u8> lineage;      // last complete covering of the current descent, k bytes per block
    int best = 1 << 30;           // fewest uncovered at the current size
    int overallSize = 1 << 30;    // smallest size attempted so far, and the fewest uncovered seen there
    int overall = 1 << 30;
    std::vector<u8> bestPts;      // blocks of `best`, k bytes each
    std::vector<u64> tabu;        // stride per block: point may not re-enter before this step
    std::vector<float> negLog;    // -ln((i+0.5)/4096)

    static int capacity(const Config& c) {
        size_t m = std::max(c.start, c.target);
        for (auto& x : c.children) m = std::max(m, x.size());
        for (auto& x : c.parents) m = std::max(m, x.size());
        return (int)m + 1;
    }
    Worker(const Config& c, Shared& s, int id_)
        : cfg(c), sh(s), id(id_), st(c.v, c.k, capacity(c)), rng(c.seed * 1000003ull + (u64)id_ * 7919ull) {
        for (auto& p : c.parents) {
            parentStates.push_back(std::make_unique<State<T>>(c.v + 1, c.k, (int)p.size()));
            parentStates.back()->load(p);
        }
        tabu.assign((size_t)st.cap * st.stride, 0);
        negLog.resize(4096);
        for (int i = 0; i < 4096; ++i) negLog[i] = (float)-std::log((i + 0.5) / 4096);
    }

    fs::path ckptPath() const { return fs::path(cfg.dir) / ("worker_" + std::to_string(id) + ".ckpt"); }

    // ---- starting points -------------------------------------------------------------------

    // Drop blocks until `size` remain, each time one of the `pool` blocks with fewest private cells.
    void dropTo(int size) {
        while (st.b > size) {
            std::vector<std::pair<int, int>> p;
            for (int i = 0; i < st.b; ++i) p.push_back({st.privateCount(i), i});
            std::sort(p.begin(), p.end());
            removeBlock(p[rng.below(std::min<u32>(cfg.pool, (u32)p.size()))].second);
        }
    }
    void removeBlock(int i) {
        int l = st.b - 1;
        st.remove(i);
        if (i != l) std::copy(&tabu[(size_t)l * st.stride], &tabu[(size_t)l * st.stride] + st.stride, &tabu[(size_t)i * st.stride]);
        std::fill(&tabu[(size_t)l * st.stride], &tabu[(size_t)l * st.stride] + st.stride, 0);
    }
    void addRandomTo(int size) {
        while (st.b < size) {
            Mask m;
            for (int n = 0; n < cfg.k;) { int p = (int)rng.below(cfg.v); if (!m.has(p)) { m.set(p); ++n; } }
            Block blk;
            for (int p = 0; p < cfg.v; ++p) if (m.has(p)) blk.push_back((u8)p);
            st.push(blk.data());
        }
    }
    // Move free seats (points whose removal uncovers nothing) at random; a covering stays a covering.
    void drift(u64 n) {
        for (u64 a = 0; a < n; ++a) {
            int i = (int)rng.below(st.b), o = st.row(i)[rng.below(cfg.k)], y = (int)rng.below(cfg.v);
            if (st.lossRow(i)[o] == 0 && !st.mask[i].has(y)) st.swapPoint(i, o, y);
        }
    }
    // Back to the last covering of this descent: drift, then drop a block again.
    void redrop() {
        st.clear(true);
        for (size_t i = 0; i < lineage.size(); i += cfg.k) st.push(&lineage[i]);
        std::fill(tabu.begin(), tabu.end(), 0);
        drift(cfg.drift);
        dropTo(aim);
        best = 1 << 30;
        noteBest();
        lastImprove = cycle = step;
    }
    void freshStart() {
        int size = 0;
        lineage.clear();
        std::string mode = cfg.init;
        if (mode == "random") {
            st.clear(true);
        } else if (mode == "child") {
            st.load(cfg.children[rng.below((u32)cfg.children.size())]);
        } else {  // pad | greedy | exact: delete a point of a covering on v+1 points
            State<T>& P = *parentStates[rng.below((u32)parentStates.size())];
            int x = (int)rng.below(P.v);
            std::vector<std::pair<int, int>> cand;
            for (int i = 0; i < P.b; ++i) if (!P.mask[i].has(x)) cand.push_back({P.privateCount(i), i});
            std::sort(cand.begin(), cand.end());
            int A = cand[rng.below(std::min<u32>(cfg.pool, (u32)cand.size()))].second;
            Deletion<T> d(P, x, A);
            Fill f;
            if (mode != "pad") {
                FillProblem fp(d.coreMask, d.holes);
                f = fp.greedy(rng);
                if (mode == "exact") f = fp.exact(f, 20000);
            }
            st.load(applyDeletion(P, x, A, d, f, rng));
        }
        if (cfg.start) size = cfg.start;
        else size = mode == "child" ? st.b - 1 : st.b;  // a deletion has already dropped one block
        size = aim = std::max(size, cfg.target);
        std::fill(tabu.begin(), tabu.end(), 0);
        dropTo(size);
        addRandomTo(size);
        best = 1 << 30;
        noteBest();
        lastImprove = cycle = step;
    }
    void restoreBest() {
        st.clear(true);
        for (size_t i = 0; i < bestPts.size(); i += cfg.k) st.push(&bestPts[i]);
        std::fill(tabu.begin(), tabu.end(), 0);
    }
    void kickBlocks(int n) {
        for (int a = 0; a < n; ++a) {
            int i = (int)rng.below(st.b);
            for (int c = 0; c < cfg.k / 2; ++c) {
                int out = st.row(i)[rng.below(cfg.k)], in = (int)rng.below(cfg.v);
                if (!st.mask[i].has(in)) st.swapPoint(i, out, in);
            }
        }
    }
    void noteBest() {
        int u = (int)st.unc.size();
        if (u >= best) return;
        best = u;
        if (aim < overallSize) { overallSize = aim; overall = u; }
        else if (aim == overallSize) overall = std::min(overall, u);
        lastImprove = step;
        bestPts.resize((size_t)st.b * cfg.k);
        for (int i = 0; i < st.b; ++i) std::memcpy(&bestPts[(size_t)i * cfg.k], st.row(i), cfg.k);
    }

    // ---- weighted local search: one move ---------------------------------------------------

    struct Around { Mask others; int p, q; i32 w; };
    std::vector<Around> around[3];
    std::vector<std::pair<int, int>> loose;   // (block, incoming point), used when everything is tabu

    void wlsMove() {
        auto& unc = st.unc;
        u32 r = unc[rng.below((u32)unc.size())];
        if (rng.next() >= (u64)(cfg.noise * 18446744073709549568.0))
            for (int s = 0; s < 3; ++s) { u32 r2 = unc[rng.below((u32)unc.size())]; if (st.cell[r2].w > st.cell[r].w) r = r2; }
        const u8* tr = &st.tp[(size_t)r * 4];

        for (int j = 0; j < T; ++j) around[j].clear();
        for (u32 u : unc) {
            const u8* x = &st.tp[(size_t)u * 4];
            for (int j = 0; j < T; ++j) for (int a = 0; a < T; ++a) if (x[a] == tr[j]) {
                Around e{Mask{}, 0, 0, st.cell[u].w};
                e.p = x[a == 0 ? 1 : 0];
                e.others.set(e.p);
                if constexpr (T == 3) { e.q = x[a == 2 ? 1 : 2]; e.others.set(e.q); }
                around[j].push_back(e);
            }
        }

        i64 bg = INT64_MIN;
        int bi = -1, bout = -1, bin = -1;
        u32 ties = 0;
        loose.clear();
        i32 m1[MAXV];
        for (int j = 0; j < T; ++j) {
            int y = tr[j], p = tr[j == 0 ? 1 : 0], q = T == 3 ? tr[j == 2 ? 1 : 2] : p;
            const u64 *ip = &st.inc[(size_t)p * st.words], *iq = &st.inc[(size_t)q * st.words], *iy = &st.inc[(size_t)y * st.words];
            for (int wi = 0; wi < st.words; ++wi) for (u64 bits = ip[wi] & iq[wi] & ~iy[wi]; bits; bits &= bits - 1) {
                int i = wi * 64 + ctz(bits);
                loose.push_back({i, y});
                if (tabu[(size_t)i * st.stride + y] > step) continue;
                const u8* P = st.row(i);
                const i32* L = st.lossRow(i);
                for (int a = 0; a < cfg.k; ++a) m1[P[a]] = 0;
                i64 M = 0;
                const Mask& bm = st.mask[i];
                for (const Around& e : around[j]) {
                    if ((e.others.w[0] & ~bm.w[0]) | (e.others.w[1] & ~bm.w[1])) continue;
                    M += e.w;
                    m1[e.p] += e.w;
                    if constexpr (T == 3) m1[e.q] += e.w;
                }
                for (int a = 0; a < cfg.k; ++a) {
                    int o = P[a];
                    if (o == p || o == q) continue;
                    i64 g = M - m1[o] - L[o];
                    if (g > bg) { bg = g; bi = i; bout = o; bin = y; ties = 1; }
                    else if (g == bg && rng.below(++ties) == 0) { bi = i; bout = o; bin = y; }
                }
            }
        }
        if (bi < 0) {
            if (loose.empty() || cfg.k <= T - 1) {  // no block holds T-1 of the points: overwrite one
                bi = (int)rng.below(st.b);
                for (int j = 0; j < T; ++j) if (!st.mask[bi].has(tr[j])) {
                    int o;
                    do o = st.row(bi)[rng.below(cfg.k)]; while (o == tr[0] || o == tr[1] || (T == 3 && o == tr[2]));
                    st.swapPoint(bi, o, tr[j]);
                }
                return;
            }
            auto [i, y] = loose[rng.below((u32)loose.size())];
            bi = i; bin = y;
            do bout = st.row(bi)[rng.below(cfg.k)]; while (bout == tr[0] || bout == tr[1] || (T == 3 && bout == tr[2]));
        }
        st.swapPoint(bi, bout, bin);
        ++accepted;
        tabu[(size_t)bi * st.stride + bout] = step + cfg.tenure + rng.below(4);
        if (cfg.weights && !(cfg.localMin && bg > 0)) {
            i32 top = 0;
            for (u32 u : st.unc) top = std::max(top, ++st.cell[u].w);
            if (top >= cfg.wcap) st.halveWeights();
        }
    }

    // ---- simulated annealing on the plain uncovered count ----------------------------------

    void saBatch(int n) {  // n proposals at one temperature
        double frac = cfg.stall ? std::min(1.0, double(step - cycle) / cfg.stall) : 1.0;
        float temp = (float)(cfg.t0 * std::pow(cfg.t1 / cfg.t0, frac));
        const int k = cfg.k, v = cfg.v;
        for (int a = 0; a < n; ++a) {
            u64 r = rng.next();
            int i = (int)(((r & 0xffff) * (u64)st.b) >> 16);
            int o = st.row(i)[((r >> 16 & 0xffff) * k) >> 16];
            int y = (int)(((r >> 32 & 0xffff) * v) >> 16);
            ++step;
            const Mask& bm = st.mask[i];
            if (bm.has(y)) continue;
            float thr = temp * negLog[r >> 52];
            int d = st.lossRow(i)[o];
            if (d - st.ucnt[y] > thr) continue;  // cannot be accepted whatever the gain
            if (st.ucnt[y]) {
                Mask m = bm;
                m.clear(o); m.set(y);
                for (u32 u : st.unc) {
                    const u8* x = &st.tp[(size_t)u * 4];
                    bool has = x[0] == y || x[1] == y || (T == 3 && x[2] == y);
                    if (has && m.has(x[0]) && m.has(x[1]) && (T == 2 || m.has(x[2]))) --d;
                }
                if (d > thr) continue;
            }
            st.swapPoint(i, o, y);
            ++accepted;
            if ((int)st.unc.size() < best) { noteBest(); if (st.unc.empty()) return; }
        }
    }

    // ---- driver ----------------------------------------------------------------------------

    void report(const char* what) {
        char buf[400];
        std::snprintf(buf, sizeof buf,
            "{\"event\":\"%s\",\"utc\":\"%s\",\"worker\":%d,\"wall\":%.2f,\"size\":%d,\"uncovered\":%d,\"best\":%d,\"overall_best\":%d,\"steps\":%llu,\"accepted\":%llu,\"restarts\":%llu,\"smallest_cover\":%d}",
            what, utcNow().c_str(), id, sh.elapsed(), st.b, (int)st.unc.size(), best, overall, (unsigned long long)step,
            (unsigned long long)accepted, (unsigned long long)restarts, solved == 1 << 30 ? 0 : solved);
        sh.event(buf);
    }

    void onCover() {
        Cover c = st.blocks();
        std::sort(c.begin(), c.end());
        c.erase(std::unique(c.begin(), c.end()), c.end());
        if (naiveUncovered(c, cfg.v, cfg.k, cfg.t) != 0) throw std::runtime_error("internal error: claimed covering fails the direct check");
        solved = std::min(solved, (int)c.size());
        aim = (int)c.size() - 1;
        lineage.clear();
        for (auto& blk : c) lineage.insert(lineage.end(), blk.begin(), blk.end());
        report("cover");
        {
            std::lock_guard<std::mutex> l(sh.mu);
            if (solved < sh.bestBlocks) {
                sh.bestBlocks = solved;
                std::string name = "cover_" + std::to_string(cfg.v) + "_" + std::to_string(cfg.k) + "_" + std::to_string(cfg.t) + "_" + std::to_string(solved) + ".txt";
                writeAtomic(fs::path(cfg.dir) / name, coverText(c));
                std::printf("[%9.2fs] worker %d: covering with %d blocks -> %s\n", sh.elapsed(), id, solved, name.c_str());
                std::fflush(stdout);
            }
        }
        if (solved <= cfg.target) { done = true; solvedAt = sh.elapsed(); if (cfg.race) gStop = true; return; }
        redrop();
    }

    void onStall() {
        ++restarts;
        double u = rng.below(1 << 20) / double(1 << 20);
        if (u < cfg.reinit) freshStart();
        else if (!lineage.empty() && u < cfg.reinit + cfg.redrop) redrop();
        else {
            restoreBest();
            kickBlocks(cfg.kick);
            lastImprove = cycle = step;
        }
    }

    void run(bool resumed) {
        if (!resumed) freshStart();
        double base = usedSeconds, nextCkpt = cfg.ckptSeconds, nextReport = cfg.reportSeconds;
        auto t0 = Clock::now();
        const bool sa = cfg.algo == "sa";
        const int batch = sa ? 1024 : 1;
        u64 sinceClock = 0;
        while (!gStop && !done) {
            if (st.unc.empty()) { onCover(); continue; }
            if (cfg.maxSteps && step >= cfg.maxSteps) break;
            if (sinceClock >= (sa ? 65536u : 256u)) {
                sinceClock = 0;
                double now = std::chrono::duration<double>(Clock::now() - t0).count();
                usedSeconds = base + now;
                if (cfg.seconds && now >= cfg.seconds) break;
                if (now >= nextReport) { report("progress"); nextReport = now + cfg.reportSeconds; }
                if (now >= nextCkpt) { save(); nextCkpt = now + cfg.ckptSeconds; }
            }
            sinceClock += batch;
            if (sa) saBatch(batch);
            else {
                ++step;
                uncSum += st.unc.size(); ++uncN;
                wlsMove();
                noteBest();
            }
            if (cfg.audit && step % cfg.audit < (u64)batch) st.audit();
            if (cfg.stall && !st.unc.empty() && step - (sa ? cycle : lastImprove) >= cfg.stall) onStall();
        }
        usedSeconds = base + std::chrono::duration<double>(Clock::now() - t0).count();
        save();
        report("stop");
    }

    // ---- checkpointing: resuming reproduces the uninterrupted run step for step ------------

    static constexpr u64 MAGIC = 0x3230504b43564f43ull;
    void save() const {
        if (cfg.dir.empty()) return;
        Blob o;
        o.put(MAGIC);
        o.put(cfg.v); o.put(cfg.k); o.put(cfg.t); o.put(cfg.seed); o.put(st.cap); o.put(st.b);
        o.put(rng); o.put(step); o.put(accepted); o.put(lastImprove); o.put(restarts); o.put(cycle);
        o.put(usedSeconds); o.put(solved); o.put(best); o.put(aim); o.put(overallSize); o.put(overall);
        o.putv(lineage);
        o.putv(bestPts); o.putv(tabu); o.putv(st.pts); o.putv(st.unc);
        std::vector<i32> w;
        for (auto& c : st.cell) w.push_back(c.w);
        o.putv(w);
        writeAtomic(ckptPath(), o.s);
    }
    bool load() {
        FILE* f = std::fopen(ckptPath().string().c_str(), "rb");
        if (!f) return false;
        Blob i;
        char buf[65536];
        for (size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) i.s.append(buf, n);
        std::fclose(f);
        u64 magic, seed; int v, k, t, cap, b;
        i.get(magic); i.get(v); i.get(k); i.get(t); i.get(seed); i.get(cap); i.get(b);
        if (magic != MAGIC || v != cfg.v || k != cfg.k || t != cfg.t || seed != cfg.seed || cap != st.cap)
            throw std::runtime_error("checkpoint does not match the options: " + ckptPath().string());
        i.get(rng); i.get(step); i.get(accepted); i.get(lastImprove); i.get(restarts); i.get(cycle);
        i.get(usedSeconds); i.get(solved); i.get(best); i.get(aim); i.get(overallSize); i.get(overall);
        i.getv(lineage);
        std::vector<u8> p; std::vector<u32> unc; std::vector<i32> w;
        i.getv(bestPts); i.getv(tabu); i.getv(p); i.getv(unc); i.getv(w);
        if (p.size() != st.pts.size() || w.size() != st.cell.size() || b < 0 || b > cap) throw std::runtime_error("corrupt checkpoint");
        for (size_t r = 0; r < w.size(); ++r) st.cell[r].w = w[r];
        st.clear(false);
        for (int a = 0; a < b; ++a) st.push(&p[(size_t)a * MAXK]);
        std::vector<u32> a1 = unc, a2 = st.unc;
        std::sort(a1.begin(), a1.end()); std::sort(a2.begin(), a2.end());
        if (a1 != a2) throw std::runtime_error("checkpoint fails its consistency check");
        st.unc = unc;  // the order matters for exact replay
        for (size_t j = 0; j < unc.size(); ++j) st.upos[unc[j]] = (i32)j;
        st.audit();
        return true;
    }
};

// ------------------------------------------------------------------------------------------------

template <int T>
int runSearch(const Config& cfg, const std::string& cmdline) {
    fs::create_directories(cfg.dir);
    Shared sh;
    sh.begin = Clock::now();
    sh.log = std::fopen((fs::path(cfg.dir) / "log.jsonl").string().c_str(), "ab");
    if (!sh.log) throw std::runtime_error("cannot open the log");
    std::vector<std::unique_ptr<Worker<T>>> w;
    std::vector<char> resumed(cfg.threads, 0);
    for (int i = 0; i < cfg.threads; ++i) {
        w.push_back(std::make_unique<Worker<T>>(cfg, sh, i));
        if (cfg.resume) resumed[i] = w[i]->load();
        else if (fs::exists(w[i]->ckptPath())) throw std::runtime_error("run directory already has checkpoints; use --resume 1 or another --dir");
        if (resumed[i]) sh.bestBlocks = std::min(sh.bestBlocks, w[i]->solved);
    }
    sh.event("{\"event\":\"start\",\"utc\":\"" + utcNow() + "\",\"command\":" + jsonStr(cmdline) + ",\"build\":" + jsonStr(std::string(__DATE__) + " " + __TIME__ +
#ifdef _MSC_VER
        " msvc " + std::to_string(_MSC_FULL_VER)
#else
        " " + std::string(__VERSION__)
#endif
        ) + ",\"hardware_threads\":" + std::to_string(std::thread::hardware_concurrency()) + ",\"resumed\":" + (cfg.resume ? "true" : "false") + "}");
    std::atomic<int> live{cfg.threads};
    std::string error;
    std::vector<std::thread> th;
    for (int i = 0; i < cfg.threads; ++i) th.emplace_back([&, i] {
        try { w[i]->run(resumed[i]); }
        catch (const std::exception& e) {
            std::lock_guard<std::mutex> l(sh.mu);
            error = e.what();
            gStop = true;
        }
        --live;
    });
    double next = cfg.reportSeconds;
    while (live > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (sh.elapsed() >= next) {
            std::printf("[%9.0fs] running, smallest covering so far: %s\n", sh.elapsed(), sh.bestBlocks == 1 << 30 ? "none" : std::to_string(sh.bestBlocks).c_str());
            std::fflush(stdout);
            next = sh.elapsed() + cfg.reportSeconds;
        }
    }
    for (auto& t : th) t.join();
    if (!error.empty()) { std::fclose(sh.log); throw std::runtime_error(error); }
    u64 steps = 0, acc = 0;
    double el = sh.elapsed();
    std::string per, when, sizes;
    int minSize = 1 << 30;
    u64 uncSum = 0, uncN = 0;
    for (auto& x : w) {
        steps += x->step; acc += x->accepted;
        per += (per.empty() ? "" : ",") + std::to_string(x->overall);
        char b2[32];
        std::snprintf(b2, sizeof b2, "%s%.2f", when.empty() ? "" : ",", x->solvedAt);
        when += b2;
        uncSum += x->uncSum; uncN += x->uncN;
        minSize = std::min(minSize, x->overallSize);
        sizes += (sizes.empty() ? "" : ",") + std::to_string(x->overallSize);
    }
    int covered = sh.bestBlocks == 1 << 30 ? 0 : sh.bestBlocks;
    char buf[400];
    std::snprintf(buf, sizeof buf, "\"smallest_cover\":%d,\"target\":%d,\"wall\":%.3f,\"steps\":%llu,\"accepted\":%llu,\"peak_mib\":%.1f",
        covered, cfg.target, el, (unsigned long long)steps, (unsigned long long)acc, peakMiB());
    std::string res = "{\"event\":\"result\",\"utc\":\"" + utcNow() + "\"," + buf + ",\"open_size\":" + std::to_string(minSize) + ",\"size_per_worker\":[" + sizes + "],\"best_uncovered_per_worker\":[" + per + "],\"solved_at\":[" + when + "],\"mean_uncovered\":" + std::to_string(uncN ? (double)uncSum / uncN : 0) + "}";
    sh.event(res);
    std::fclose(sh.log);
    std::printf("%s\n", res.c_str());
    return covered && covered <= cfg.target ? 0 : 3;
}

// Every (deleted point, dropped block) pair of a parent covering on v+1 points.
template <int T>
int runProfile(const Cover& parent, int pv, int k, const std::string& out, int top, u64 nodes, u64 seed) {
    State<T> P(pv, k, (int)parent.size());
    P.load(parent);
    if (!P.unc.empty()) throw std::runtime_error("the parent is not a covering");
    Rng rng(seed);
    struct Row { int x, A, deg, holes, cap, greedy; int exact = -1; bool opt = false; u64 nodes = 0; };
    std::vector<Row> rows;
    auto t0 = Clock::now();
    int minAlt = 1 << 30;
    for (int x = 0; x < pv; ++x) for (int A = 0; A < P.b; ++A) if (!P.mask[A].has(x)) {
        Deletion<T> d(P, x, A);
        FillProblem fp(d.coreMask, d.holes);
        for (auto& o : fp.byHole) minAlt = std::min(minAlt, (int)o.size());
        rows.push_back({x + 1, A + 1, (int)d.core.size(), fp.holes, fp.capacity(), fp.greedy(rng).misses});
    }
    double profile = std::chrono::duration<double>(Clock::now() - t0).count();
    if (minAlt < T) throw std::runtime_error("internal error: a hole has fewer than t eligible cores");
    std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        return std::tuple(std::max(0, a.holes - a.cap), a.greedy, a.x, a.A) < std::tuple(std::max(0, b.holes - b.cap), b.greedy, b.x, b.A);
    });
    t0 = Clock::now();
    int bestMiss = 1 << 30, solvedOpt = 0;
    for (int i = 0; i < (int)rows.size() && i < top && !gStop; ++i) {
        Row& r = rows[i];
        Deletion<T> d(P, r.x - 1, r.A - 1);
        FillProblem fp(d.coreMask, d.holes);
        Fill f = fp.exact(fp.greedy(rng), nodes);
        r.exact = f.misses; r.opt = f.optimal; r.nodes = f.nodes;
        solvedOpt += f.optimal;
        Cover c = applyDeletion(P, r.x - 1, r.A - 1, d, f, rng);
        i64 actual = naiveUncovered(c, pv - 1, k, T);
        if (actual > f.misses) throw std::runtime_error("internal error: fill leaves more holes than predicted");
        if (f.misses < bestMiss || actual == 0) {
            bestMiss = std::min(bestMiss, f.misses);
            if (actual == 0 && !out.empty()) writeAtomic(out + ".cover.txt", coverText(c));
        }
    }
    double solve = std::chrono::duration<double>(Clock::now() - t0).count();
    if (!out.empty()) {
        std::string s = "deleted_point,dropped_row,degree,holes,capacity,greedy_misses,exact_misses,proven,nodes\n";
        for (auto& r : rows) {
            s += std::to_string(r.x) + "," + std::to_string(r.A) + "," + std::to_string(r.deg) + "," + std::to_string(r.holes) + "," + std::to_string(r.cap) + "," + std::to_string(r.greedy) + ",";
            s += (r.exact < 0 ? "," : std::to_string(r.exact) + "," + (r.opt ? "1" : "0")) + "," + std::to_string(r.nodes) + "\n";
        }
        writeAtomic(out, s);
    }
    int ruled = 0, bestGreedy = 1 << 30;
    for (auto& r : rows) { ruled += r.cap < r.holes; bestGreedy = std::min(bestGreedy, r.greedy); }
    std::printf("{\"pairs\":%zu,\"ruled_out_by_capacity\":%d,\"best_greedy_misses\":%d,\"solved\":%d,\"proven\":%d,\"best_exact_misses\":%d,\"min_alternatives\":%d,\"profile_seconds\":%.3f,\"solve_seconds\":%.3f}\n",
        rows.size(), ruled, bestGreedy, std::min(top, (int)rows.size()), solvedOpt, bestMiss, minAlt, profile, solve);
    return 0;
}

// Randomised consistency tests of the incremental state and of the exact fill.
template <int T>
void selftestState(int v, int k, int b, u64 seed, int moves) {
    Config cfg;
    cfg.v = v; cfg.k = k; cfg.t = T; cfg.start = b; cfg.target = 1; cfg.init = "random"; cfg.seed = seed; cfg.wcap = 40;
    Shared sh;
    Worker<T> w(cfg, sh, 0);
    w.freshStart();
    State<T>& s = w.st;
    s.audit();
    Rng rng(seed);
    for (int i = 0; i < moves; ++i) {
        int c = (int)rng.below(10);
        if (c < 6) {  // random swap: predicted change of the weighted cost against the real one
            int blk = (int)rng.below(s.b), o = s.row(blk)[rng.below(k)], y = (int)rng.below(v);
            if (s.mask[blk].has(y)) continue;
            auto cost = [&] { i64 z = 0; for (u32 r : s.unc) z += s.cell[r].w; return z; };
            i64 before = cost(), gain = 0;
            Mask m = s.mask[blk];
            m.clear(o); m.set(y);
            for (u32 r : s.unc) { const u8* x = &s.tp[(size_t)r * 4]; bool in = true; for (int j = 0; j < T; ++j) in = in && m.has(x[j]); if (in) gain += s.cell[r].w; }
            i64 predicted = before + s.lossRow(blk)[o] - gain;
            s.swapPoint(blk, o, y);
            if (cost() != predicted) throw std::runtime_error("selftest: wrong move delta");
            if (rng.below(2)) {  // and back again
                s.swapPoint(blk, y, o);
                if (cost() != before) throw std::runtime_error("selftest: inverse move");
            }
        } else if (c < 9) {
            if (!s.unc.empty()) { ++w.step; w.wlsMove(); }
        } else if (s.b > 2 && rng.below(2)) w.removeBlock((int)rng.below(s.b));
        else w.addRandomTo(std::min(s.b + 1, s.cap));
        s.audit();
    }
    w.step = 0;
    if (!s.unc.empty()) w.saBatch(2000);
    s.audit();
}

static void selftestFill(u64 seed) {  // exact fill against exhaustive enumeration
    Rng rng(seed);
    int v = 8, nc = 1 + (int)rng.below(5), size = 3 + (int)rng.below(2);
    std::vector<Mask> cores;
    for (int i = 0; i < nc; ++i) { Mask m; for (int n = 0; n < size;) { int p = (int)rng.below(v); if (!m.has(p)) { m.set(p); ++n; } } cores.push_back(m); }
    std::vector<std::vector<u8>> H;
    for (int a = 0; a < v; ++a) for (int b = a + 1; b < v; ++b) for (int c = b + 1; c < v; ++c) {
        bool in = false;
        for (auto& m : cores) in = in || (m.has(a) && m.has(b) && m.has(c));
        if (!in && rng.below(4) == 0) H.push_back({(u8)a, (u8)b, (u8)c});
    }
    if (H.empty()) return;
    FillProblem fp(cores, H);
    Fill g = fp.greedy(rng), e = fp.exact(g, ~0ull);
    int best = 1 << 30;
    std::vector<int> y(nc, 0);
    for (;;) {
        int miss = 0;
        for (auto& h : H) {
            bool ok = false;
            for (int i = 0; i < nc && !ok; ++i) { Mask m = cores[i]; m.set(y[i]); ok = m.has(h[0]) && m.has(h[1]) && m.has(h[2]); }
            miss += !ok;
        }
        best = std::min(best, miss);
        int i = 0;
        while (i < nc && ++y[i] == v) y[i++] = 0;
        if (i == nc) break;
    }
    if (best != e.misses || !e.optimal || g.misses < best) throw std::runtime_error("selftest: exact fill is not optimal");
    if (e.misses < fp.holes - fp.capacity()) throw std::runtime_error("selftest: capacity bound violated");
}

static int runSelftest(u64 seed) {
    for (u64 s = seed; s < seed + 8; ++s) {
        selftestState<3>(9, 4, 12, s, 300);
        selftestState<3>(17, 6, 30, s, 150);
        selftestState<3>(70, 9, 20, s, 25);
        selftestState<3>(61, 14, 70, s, 25);
        selftestState<2>(13, 4, 13, s, 300);
        selftestState<2>(66, 8, 80, s, 60);
    }
    for (u64 s = seed; s < seed + 300; ++s) selftestFill(s);
    std::printf("selftest passed\n");
    return 0;
}

static void usage() {
    std::puts(
        "covsearch search  --v V --k K --t T --target B --dir RUNDIR [options]\n"
        "covsearch profile --pv V+1 --k K --t T --parent FILE [--out CSV] [--top 48] [--nodes 200000] [--seed 1]\n"
        "covsearch selftest [--seed 1]\n"
        "\nsearch options\n"
        "  --start B0        first size attempted (default: one block below the starting covering)\n"
        "  --init MODE       child | pad | greedy | exact | random (default child if --child given)\n"
        "  --child FILE      covering on v points, repeatable\n"
        "  --parent FILE     covering on v+1 points, repeatable (for pad, greedy, exact)\n"
        "  --algo wls|sa     weighted local search or simulated annealing\n"
        "  --threads N --seed S --seconds X --max-steps N (per worker)\n"
        "  --stall N         wls: moves without a new best before restarting; sa: proposals per cooling cycle\n"
        "  --reinit P        probability that a restart takes a new starting point and descends again (0.1)\n"
        "  --redrop P        probability that it returns to its last covering and drops another block (0.45); else kick\n"
        "  --drift N         random proposals moving free seats before such a drop (20000)\n"
        "  --kick N          blocks perturbed when restarting from the best (3)\n"
        "  --pool N          drop one of the N blocks with fewest private subsets (8)\n"
        "  --weights 0|1 --local-min 0|1 --wcap N --tenure N --noise P      (wls)\n"
        "  --t0 X --t1 X     start and end temperature (sa)\n"
        "  --race 0|1        1: stop everyone when one worker reaches the target; 0: each worker stops alone (benchmarks)\n"
        "  --resume 1        continue from the checkpoints in RUNDIR\n"
        "  --checkpoint S --report S   seconds between checkpoints / progress lines\n"
        "  --priority low|normal --audit N\n"
        "exit status: 0 target reached, 3 stopped without reaching it, 1 error");
}

int main(int argc, char** argv) try {
    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);
#ifdef SIGBREAK
    std::signal(SIGBREAK, onSignal);
#endif
    std::string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "selftest") return runSelftest((u64)Options::parse(argc, argv, 2, {"seed"}).i("seed", 1));
    if (cmd == "profile") {
        auto o = Options::parse(argc, argv, 2, {"pv", "k", "t", "parent", "out", "top", "nodes", "seed"});
        int pv = (int)o.i("pv", 0), k = (int)o.i("k", 0), t = (int)o.i("t", 3);
        if (pv < 3 || pv > MAXV || k < t || k >= pv || k > MAXK || (t != 2 && t != 3)) throw std::runtime_error("bad parameters");
        Cover p = readCover(o.s("parent", ""), pv, k);
        auto f = t == 3 ? runProfile<3> : runProfile<2>;
        return f(p, pv, k, o.s("out", ""), (int)o.i("top", 48), (u64)o.i("nodes", 200000), (u64)o.i("seed", 1));
    }
    if (cmd != "search") { usage(); return cmd.empty() || cmd == "help" ? 0 : 1; }

    auto o = Options::parse(argc, argv, 2, {"v", "k", "t", "target", "dir", "start", "init", "child", "parent", "algo", "threads", "seed", "seconds",
        "max-steps", "stall", "reinit", "redrop", "drift", "kick", "pool", "weights", "local-min", "wcap", "tenure", "noise", "t0", "t1", "resume", "checkpoint", "report", "race", "priority", "audit"});
    Config c;
    c.v = (int)o.i("v", 0); c.k = (int)o.i("k", 0); c.t = (int)o.i("t", 3);
    if ((c.t != 2 && c.t != 3) || c.k <= c.t || c.v <= c.k || c.v >= MAXV || c.k > MAXK) throw std::runtime_error("need t in {2,3}, t < k < v < 128, k <= 32");
    c.target = (int)o.i("target", 0);
    c.start = (int)o.i("start", 0);
    if (c.target < 1 || (c.start && c.start < c.target)) throw std::runtime_error("need 1 <= target <= start");
    c.dir = o.s("dir", "");
    if (c.dir.empty()) throw std::runtime_error("--dir is required");
    for (auto& f : o.list("child")) c.children.push_back(readCover(f, c.v, c.k));
    for (auto& f : o.list("parent")) c.parents.push_back(readCover(f, c.v + 1, c.k));
    for (auto& p : c.parents) if (naiveUncovered(p, c.v + 1, c.k, c.t) != 0) throw std::runtime_error("a --parent file is not a covering");
    c.init = o.s("init", !c.children.empty() ? "child" : !c.parents.empty() ? "exact" : "random");
    if (c.init != "child" && c.init != "pad" && c.init != "greedy" && c.init != "exact" && c.init != "random") throw std::runtime_error("bad --init");
    if (c.init == "child" && c.children.empty()) throw std::runtime_error("--init child needs --child");
    if ((c.init == "pad" || c.init == "greedy" || c.init == "exact") && c.parents.empty()) throw std::runtime_error("this --init needs --parent");
    if (c.init == "random" && !c.start) c.start = c.target;
    c.algo = o.s("algo", "wls");
    if (c.algo != "wls" && c.algo != "sa") throw std::runtime_error("bad --algo");
    c.threads = (int)o.i("threads", 1);
    if (c.threads < 1 || c.threads > 256) throw std::runtime_error("bad --threads");
    c.seed = (u64)o.i("seed", 1);
    c.seconds = o.d("seconds", 0);
    c.maxSteps = (u64)o.i("max-steps", 0);
    c.stall = (u64)o.i("stall", c.algo == "sa" ? 200000000 : 200000);
    c.reinit = o.d("reinit", 0.1);
    c.redrop = o.d("redrop", 0.45);
    c.drift = (u64)o.i("drift", 20000);
    c.kick = (int)o.i("kick", 3);
    c.pool = std::max(1, (int)o.i("pool", 8));
    c.weights = o.i("weights", 1) != 0;
    c.localMin = o.i("local-min", 1) != 0;
    c.wcap = (int)std::clamp<i64>(o.i("wcap", 8), 4, 1 << 20);
    c.tenure = (int)o.i("tenure", 7);
    c.noise = std::clamp(o.d("noise", 0.05), 0.0, 1.0);
    c.t0 = o.d("t0", 0.6); c.t1 = o.d("t1", 0.2);
    if (!(c.t0 > 0 && c.t1 > 0)) throw std::runtime_error("temperatures must be positive");
    c.resume = o.i("resume", 0) != 0;
    c.race = o.i("race", 1) != 0;
    c.ckptSeconds = o.d("checkpoint", 60);
    c.reportSeconds = o.d("report", 60);
    c.audit = (u64)o.i("audit", 0);
#ifdef _WIN32
    if (o.s("priority", "normal") == "low") SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    return c.t == 3 ? runSearch<3>(c, o.line) : runSearch<2>(c, o.line);
} catch (const std::exception& e) {
    std::fprintf(stderr, "error: %s\n", e.what());
    return 1;
}
