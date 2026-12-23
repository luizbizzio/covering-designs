// Incremental state of a candidate covering: v points, blocks of size k, strength T (2 or 3).
//
// For every T-subset ("cell") we keep the number of blocks containing it, the XOR of their ids
// (which is the unique owner when the count is one) and a weight. For every (block, point) seat we
// keep loss[block][point] = total weight of cells owned only by that block and containing the point,
// i.e. exactly what becomes uncovered when the point leaves the block. Uncovered cells are a dense
// vector with positions, so everything a move needs is O(1) or O(#uncovered).
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _MSC_VER
#include <intrin.h>
#endif

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;

inline int popcnt(u64 x) {
#ifdef _MSC_VER
    return (int)__popcnt64(x);
#else
    return __builtin_popcountll(x);
#endif
}
inline int ctz(u64 x) {
#ifdef _MSC_VER
    unsigned long i;
    _BitScanForward64(&i, x);
    return (int)i;
#else
    return __builtin_ctzll(x);
#endif
}

struct Mask {
    u64 w[2] = {0, 0};
    void set(int p) { w[p >> 6] |= 1ull << (p & 63); }
    void clear(int p) { w[p >> 6] &= ~(1ull << (p & 63)); }
    bool has(int p) const { return w[p >> 6] >> (p & 63) & 1; }
    bool operator==(const Mask&) const = default;
    auto operator<=>(const Mask&) const = default;
};

struct Rng {  // xoshiro256**, seeded with splitmix64; four words of state, trivially checkpointable
    u64 s[4];
    explicit Rng(u64 seed = 1) {
        for (auto& x : s) {
            u64 z = (seed += 0x9e3779b97f4a7c15ull);
            z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
            z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
            x = z ^ (z >> 31);
        }
    }
    static u64 rotl(u64 x, int k) { return (x << k) | (x >> (64 - k)); }
    u64 next() {
        u64 r = rotl(s[1] * 5, 7) * 9, t = s[1] << 17;
        s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3]; s[2] ^= t; s[3] = rotl(s[3], 45);
        return r;
    }
    u32 below(u32 n) { return (u32)(((next() >> 32) * n) >> 32); }
};

constexpr int MAXV = 128, MAXK = 32;
using Block = std::vector<u8>;   // sorted zero-based points
using Cover = std::vector<Block>;

struct Cell {
    u16 cnt;
    u16 own;
    i32 w;
};

template <int T>
struct State {
    static_assert(T == 2 || T == 3);
    static constexpr i32 WMAX = 1 << 20;

    int v, k, b = 0, stride, words, cap;
    u32 ncells;
    u32 c2[MAXV + 1], c3[MAXV + 1];
    std::vector<Cell> cell;
    std::vector<i32> upos;
    std::vector<u32> unc;
    std::vector<u8> tp;        // 4 bytes per cell: its points
    std::vector<u8> pts;       // MAXK bytes per block: sorted points
    std::vector<Mask> mask;
    std::vector<i32> loss;     // stride entries per block
    std::vector<u64> inc;      // words per point: which blocks contain it
    i32 ucnt[MAXV];            // number of uncovered cells containing each point

    State(int v_, int k_, int cap_) : v(v_), k(k_), cap(cap_) {
        if (!(v <= MAXV && k <= MAXK && k >= T && v >= k)) throw std::runtime_error("unsupported parameters");
        if (cap < 1 || cap > 65535) throw std::runtime_error("unsupported number of blocks");
        for (u32 n = 0; n <= MAXV; ++n) {
            c2[n] = n * (n - (n > 0)) / 2;
            c3[n] = n < 3 ? 0 : (u32)((u64)n * (n - 1) * (n - 2) / 6);
        }
        ncells = T == 3 ? c3[v] : c2[v];
        stride = (v + 15) & ~15;
        words = (cap + 63) / 64;
        cell.resize(ncells);
        upos.resize(ncells);
        unc.reserve(ncells);
        tp.assign((size_t)ncells * 4, 0);
        u32 r = 0;
        if constexpr (T == 3) {
            for (int c = 0; c < v; ++c) for (int q = 0; q < c; ++q) for (int p = 0; p < q; ++p, ++r) {
                u8* x = &tp[(size_t)r * 4]; x[0] = (u8)p; x[1] = (u8)q; x[2] = (u8)c;
            }
        } else {
            for (int q = 0; q < v; ++q) for (int p = 0; p < q; ++p, ++r) {
                u8* x = &tp[(size_t)r * 4]; x[0] = (u8)p; x[1] = (u8)q;
            }
        }
        pts.resize((size_t)cap * MAXK);
        mask.resize(cap);
        loss.resize((size_t)cap * stride);
        inc.resize((size_t)v * words);
        clear(true);
    }

    void clear(bool resetWeights) {
        b = 0;
        std::fill(pts.begin(), pts.end(), 0);
        unc.clear();
        std::fill(std::begin(ucnt), std::end(ucnt), 0);
        for (u32 r = 0; r < ncells; ++r) {
            cell[r].cnt = 0; cell[r].own = 0;
            if (resetWeights) cell[r].w = 1;
            addUnc(r);
        }
        std::fill(loss.begin(), loss.end(), 0);
        std::fill(inc.begin(), inc.end(), 0);
    }

    void load(const Cover& c, bool resetWeights = true) {
        if ((int)c.size() > cap) throw std::runtime_error("too many blocks for this state");
        clear(resetWeights);
        for (auto& blk : c) push(blk.data());
    }
    Cover blocks() const {
        Cover c;
        for (int i = 0; i < b; ++i) c.emplace_back(&pts[(size_t)i * MAXK], &pts[(size_t)i * MAXK] + k);
        return c;
    }

    const u8* row(int blk) const { return &pts[(size_t)blk * MAXK]; }
    i32* lossRow(int blk) { return &loss[(size_t)blk * stride]; }
    const i32* lossRow(int blk) const { return &loss[(size_t)blk * stride]; }

    void addUnc(u32 r) {
        upos[r] = (i32)unc.size();
        unc.push_back(r);
        for (int j = 0; j < T; ++j) ++ucnt[tp[(size_t)r * 4 + j]];
    }
    void remUnc(u32 r) {
        u32 l = unc.back();
        unc[upos[r]] = l; upos[l] = upos[r];
        unc.pop_back(); upos[r] = -1;
        for (int j = 0; j < T; ++j) --ucnt[tp[(size_t)r * 4 + j]];
    }
    void addLoss(int blk, u32 r, i32 d) {
        i32* L = lossRow(blk);
        const u8* x = &tp[(size_t)r * 4];
        L[x[0]] += d; L[x[1]] += d;
        if constexpr (T == 3) L[x[2]] += d;
    }
    void gainCell(u32 r, int blk) {
        Cell& c = cell[r];
        if (c.cnt == 0) { remUnc(r); addLoss(blk, r, c.w); }
        else if (c.cnt == 1) addLoss(c.own, r, -c.w);
        ++c.cnt; c.own ^= (u16)blk;
    }
    void loseCell(u32 r, int blk) {
        Cell& c = cell[r];
        --c.cnt; c.own ^= (u16)blk;
        if (c.cnt == 0) { addUnc(r); addLoss(blk, r, -c.w); }
        else if (c.cnt == 1) addLoss(c.own, r, c.w);
    }

    // f(rank) for every T-set {x} + (T-1)-subset of the n sorted points P (x not in P)
    template <class F>
    void cellsWith(const u8* P, int n, int x, F&& f) const {
        int m = 0;
        while (m < n && P[m] < x) ++m;
        if constexpr (T == 2) {
            for (int i = 0; i < m; ++i) f(c2[x] + P[i]);
            for (int i = m; i < n; ++i) f(c2[P[i]] + x);
        } else {
            for (int j = 1; j < m; ++j) { u32 base = c3[x] + c2[P[j]]; for (int i = 0; i < j; ++i) f(base + P[i]); }
            for (int j = m; j < n; ++j) {
                u32 base = c3[P[j]] + c2[x];
                for (int i = 0; i < m; ++i) f(base + P[i]);
                base = c3[P[j]] + x;
                for (int i = m; i < j; ++i) f(base + c2[P[i]]);
            }
        }
    }
    template <class F>
    void cellsOf(const u8* P, int n, F&& f) const {
        for (int m = T - 1; m < n; ++m) cellsWith(P, m, P[m], f);
    }

    void push(const u8* P) {
        int i = b++;
        std::memcpy(&pts[(size_t)i * MAXK], P, k);
        mask[i] = Mask{};
        for (int j = 0; j < k; ++j) { mask[i].set(P[j]); inc[(size_t)P[j] * words + (i >> 6)] |= 1ull << (i & 63); }
        cellsOf(P, k, [&](u32 r) { gainCell(r, i); });
    }

    void remove(int i) {  // the last block takes id i
        const u8* P = row(i);
        cellsOf(P, k, [&](u32 r) { loseCell(r, i); });
        for (int j = 0; j < k; ++j) inc[(size_t)P[j] * words + (i >> 6)] &= ~(1ull << (i & 63));
        int l = b - 1;
        if (i != l) {
            const u8* Q = row(l);
            cellsOf(Q, k, [&](u32 r) { cell[r].own ^= (u16)(l ^ i); });
            for (int j = 0; j < k; ++j) {
                u64* w = &inc[(size_t)Q[j] * words];
                w[l >> 6] &= ~(1ull << (l & 63));
                w[i >> 6] |= 1ull << (i & 63);
            }
            std::memcpy(&pts[(size_t)i * MAXK], Q, MAXK);
            mask[i] = mask[l];
            std::copy(lossRow(l), lossRow(l) + stride, lossRow(i));
        }
        std::fill(lossRow(l), lossRow(l) + stride, 0);
        std::memset(&pts[(size_t)l * MAXK], 0, MAXK);  // unused slots stay zero so checkpoints are canonical
        --b;
    }

    void swapPoint(int i, int out, int in) {
        u8* P = &pts[(size_t)i * MAXK];
        int j = 0;
        while (P[j] != out) ++j;
        for (; j + 1 < k; ++j) P[j] = P[j + 1];
        cellsWith(P, k - 1, out, [&](u32 r) { loseCell(r, i); });
        cellsWith(P, k - 1, in, [&](u32 r) { gainCell(r, i); });
        for (j = k - 1; j > 0 && P[j - 1] > in; --j) P[j] = P[j - 1];
        P[j] = (u8)in;
        mask[i].clear(out); mask[i].set(in);
        inc[(size_t)out * words + (i >> 6)] &= ~(1ull << (i & 63));
        inc[(size_t)in * words + (i >> 6)] |= 1ull << (i & 63);
    }

    // unweighted number of cells covered only by block i
    int privateCount(int i) const {
        int n = 0;
        cellsOf(row(i), k, [&](u32 r) { n += cell[r].cnt == 1; });
        return n;
    }
    bool duplicate(int i, int out, int in) const {
        Mask m = mask[i];
        m.clear(out); m.set(in);
        for (int j = 0; j < b; ++j) if (mask[j] == m) return true;
        return false;
    }

    void rebuildLoss() {
        std::fill(loss.begin(), loss.end(), 0);
        for (u32 r = 0; r < ncells; ++r) if (cell[r].cnt == 1) addLoss(cell[r].own, r, cell[r].w);
    }
    void halveWeights() {
        for (auto& c : cell) c.w = std::max(1, c.w / 2);
        rebuildLoss();
    }

    // Recompute everything the slow way and compare. Throws on any mismatch.
    void audit() const {
        std::vector<u32> cnt(ncells, 0), own(ncells, 0);
        auto fail = [](const char* m) { throw std::runtime_error(std::string("audit failed: ") + m); };
        for (int i = 0; i < b; ++i) {
            for (int j = 0; j < k; ++j) {
                if (row(i)[j] >= v || (j && row(i)[j] <= row(i)[j - 1])) fail("block not sorted or out of range");
                if (!mask[i].has(row(i)[j])) fail("mask");
            }
            if (popcnt(mask[i].w[0]) + popcnt(mask[i].w[1]) != k) fail("mask size");
        }
        std::vector<i64> L((size_t)b * stride, 0);
        std::vector<int> uc(MAXV, 0);
        size_t nu = 0;
        u64 total = 0;
        for (u32 r = 0; r < ncells; ++r) {
            const u8* x = &tp[(size_t)r * 4];
            u32 c = 0, o = 0;
            for (int i = 0; i < b; ++i) {
                bool in = true;
                for (int j = 0; j < T; ++j) in = in && mask[i].has(x[j]);
                if (in) { ++c; o ^= i; }
            }
            total += c;
            if (c != cell[r].cnt || o != cell[r].own) fail("count or owner");
            if (cell[r].w < 1) fail("weight");
            if (c == 1) for (int j = 0; j < T; ++j) L[(size_t)o * stride + x[j]] += cell[r].w;
            if (c == 0) {
                ++nu;
                for (int j = 0; j < T; ++j) ++uc[x[j]];
                if (upos[r] < 0 || unc[upos[r]] != r) fail("uncovered position");
            } else if (upos[r] != -1) fail("stale uncovered position");
        }
        if (nu != unc.size()) fail("uncovered size");
        if (total != (u64)b * (T == 3 ? (u64)k * (k - 1) * (k - 2) / 6 : (u64)k * (k - 1) / 2)) fail("incidences");
        for (size_t i = 0; i < L.size(); ++i) if (L[i] != loss[i]) fail("loss cache");
        for (int p = 0; p < v; ++p) {
            if (uc[p] != ucnt[p]) fail("ucnt");
            for (int i = 0; i < words * 64; ++i) {
                bool in = inc[(size_t)p * words + (i >> 6)] >> (i & 63) & 1;
                if (in != (i < b && mask[i].has(p))) fail("incidence bitset");
            }
        }
    }
};

// Direct check used before anything is written as a covering; independent of State's bookkeeping.
inline i64 naiveUncovered(const Cover& c, int v, int k, int t) {
    std::vector<Mask> m;
    for (auto& blk : c) {
        Mask x;
        for (int p : blk) { if (p >= v || x.has(p)) return -1; x.set(p); }
        if ((int)blk.size() != k) return -1;
        m.push_back(x);
    }
    i64 missing = 0;
    for (int a = 0; a < v; ++a) for (int q = a + 1; q < v; ++q) {
        if (t == 2) {
            bool ok = false;
            for (auto& x : m) if (x.has(a) && x.has(q)) { ok = true; break; }
            missing += !ok;
        } else for (int r = q + 1; r < v; ++r) {
            bool ok = false;
            for (auto& x : m) if (x.has(a) && x.has(q) && x.has(r)) { ok = true; break; }
            missing += !ok;
        }
    }
    return missing;
}

inline Cover readCover(const std::string& path, int v, int k) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) throw std::runtime_error("cannot open " + path);
    std::string s;
    char buf[65536];
    for (size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) s.append(buf, n);
    std::fclose(f);
    Cover c;
    Block cur;
    s.push_back('\n');
    for (size_t i = 0; i < s.size();) {
        char ch = s[i];
        if (ch >= '0' && ch <= '9') {
            int x = 0;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9' && x < 100000) x = x * 10 + (s[i++] - '0');
            if (x < 1 || x > v) throw std::runtime_error(path + ": point out of range");
            cur.push_back((u8)(x - 1));
            continue;
        }
        if (ch == '\n' && !cur.empty()) {
            std::sort(cur.begin(), cur.end());
            if ((int)cur.size() != k || std::adjacent_find(cur.begin(), cur.end()) != cur.end())
                throw std::runtime_error(path + ": bad block at row " + std::to_string(c.size() + 1));
            c.push_back(cur);
            cur.clear();
        } else if (ch != '\n' && ch != '\r' && ch != ' ' && ch != '\t' && ch != ',') {
            throw std::runtime_error(path + ": unexpected character");
        }
        ++i;
    }
    return c;
}

inline std::string coverText(Cover c) {
    std::sort(c.begin(), c.end());
    std::string s;
    for (auto& blk : c) for (size_t j = 0; j < blk.size(); ++j) s += std::to_string(blk[j] + 1) + (j + 1 < blk.size() ? ' ' : '\n');
    return s;
}
