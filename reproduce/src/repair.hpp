// Point deletion with one dropped block, and the "one free seat per core" fill problem.
//
// Parent: covering on v+1 points. Delete x, drop block A (x not in A). Blocks through x become cores
// of k-1 points with one free seat. The holes are the T-sets covered only by A. A hole H is fixed by
// core S with label y exactly when H \ S = {y}.
#pragma once
#include "cover_state.hpp"

struct Fill {
    std::vector<int> label;  // per core, -1 = nothing useful
    int misses = 0;
    bool optimal = false;    // misses is the proven minimum for these cores and this drop
    u64 nodes = 0;
};

struct FillProblem {
    using Bits = std::vector<u64>;
    int holes = 0, words = 0;
    struct Option { int core, y; Bits bits; };
    std::vector<Option> opt;
    std::vector<std::vector<int>> byCore, byHole;

    FillProblem(const std::vector<Mask>& cores, const std::vector<std::vector<u8>>& H) {
        holes = (int)H.size();
        words = (holes + 63) / 64;
        byCore.resize(cores.size());
        byHole.resize(holes);
        for (int s = 0; s < (int)cores.size(); ++s) {
            int at[MAXV];
            std::fill(at, at + MAXV, -1);
            for (int h = 0; h < holes; ++h) {
                int miss = -1, n = 0;
                for (int p : H[h]) if (!cores[s].has(p)) { miss = p; ++n; }
                if (n != 1) continue;
                if (at[miss] < 0) {
                    at[miss] = (int)opt.size();
                    byCore[s].push_back(at[miss]);
                    opt.push_back({s, miss, Bits(words, 0)});
                }
                opt[at[miss]].bits[h >> 6] |= 1ull << (h & 63);
                byHole[h].push_back(at[miss]);
            }
        }
    }

    int gain(int o, const Bits& left) const {
        int n = 0;
        for (int i = 0; i < words; ++i) n += popcnt(opt[o].bits[i] & left[i]);
        return n;
    }
    Bits all() const {
        Bits b(words, 0);
        for (int h = 0; h < holes; ++h) b[h >> 6] |= 1ull << (h & 63);
        return b;
    }
    // sum over free cores of the best single label: an upper bound on holes that can be filled
    int capacity(const Bits& left, const std::vector<char>& used) const {
        int q = 0;
        for (size_t s = 0; s < byCore.size(); ++s) if (!used[s]) {
            int m = 0;
            for (int o : byCore[s]) m = std::max(m, gain(o, left));
            q += m;
        }
        return q;
    }
    int capacity() const { return capacity(all(), std::vector<char>(byCore.size(), 0)); }

    Fill greedy(Rng& rng) const {
        Fill f;
        f.label.assign(byCore.size(), -1);
        Bits left = all();
        std::vector<char> used(byCore.size(), 0);
        for (;;) {
            int best = 0, bo = -1, ties = 0;
            for (int o = 0; o < (int)opt.size(); ++o) if (!used[opt[o].core]) {
                int g = gain(o, left);
                if (g > best) { best = g; bo = o; ties = 1; }
                else if (g == best && g > 0 && rng.below(++ties) == 0) bo = o;
            }
            if (bo < 0) break;
            used[opt[bo].core] = 1;
            f.label[opt[bo].core] = opt[bo].y;
            for (int i = 0; i < words; ++i) left[i] &= ~opt[bo].bits[i];
        }
        for (u64 x : left) f.misses += popcnt(x);
        return f;
    }

    // Branch and bound for the minimum number of misses. Deterministic given the warm start.
    Fill exact(const Fill& warm, u64 nodeLimit) const {
        Search s{*this, warm, std::vector<int>(byCore.size(), -1), std::vector<char>(byCore.size(), 0), nodeLimit};
        s.go(all(), 0);
        s.best.nodes = s.nodes;
        s.best.optimal = s.nodes < nodeLimit;
        return s.best;
    }

private:
    struct Search {
        const FillProblem& P;
        Fill best;
        std::vector<int> label;
        std::vector<char> used;
        u64 limit, nodes = 0;
        void go(const Bits& left, int missed) {
            if (nodes >= limit) return;
            ++nodes;
            int rem = 0;
            for (u64 x : left) rem += popcnt(x);
            if (rem == 0) {
                if (missed < best.misses) { best.misses = missed; best.label = label; }
                return;
            }
            if (missed + std::max(0, rem - P.capacity(left, used)) >= best.misses) return;
            // branch on the hole with the fewest remaining options
            int bh = -1, bn = 1 << 30;
            for (int i = 0; i < P.words; ++i) for (u64 x = left[i]; x; x &= x - 1) {
                int h = i * 64 + ctz(x), n = 0;
                for (int o : P.byHole[h]) n += !used[P.opt[o].core];
                if (n < bn) { bn = n; bh = h; }
            }
            std::vector<std::pair<int, int>> order;
            for (int o : P.byHole[bh]) if (!used[P.opt[o].core]) order.push_back({-P.gain(o, left), o});
            std::sort(order.begin(), order.end());
            for (auto [g, o] : order) {
                Bits l2 = left;
                for (int i = 0; i < P.words; ++i) l2[i] &= ~P.opt[o].bits[i];
                used[P.opt[o].core] = 1;
                label[P.opt[o].core] = P.opt[o].y;
                go(l2, missed);
                used[P.opt[o].core] = 0;
                label[P.opt[o].core] = -1;
                if (nodes >= limit) return;
            }
            Bits l2 = left;  // or give this hole up
            l2[bh >> 6] &= ~(1ull << (bh & 63));
            go(l2, missed + 1);
        }
    };
};

// The deletion of x and drop of A, as a fill problem.
template <int T>
struct Deletion {
    std::vector<int> core;                 // parent ids of blocks through x
    std::vector<Mask> coreMask;            // without x
    std::vector<std::vector<u8>> holes;    // parent labels

    Deletion(const State<T>& parent, int x, int A) {
        for (int i = 0; i < parent.b; ++i) if (parent.mask[i].has(x)) {
            Mask m = parent.mask[i];
            m.clear(x);
            core.push_back(i);
            coreMask.push_back(m);
        }
        parent.cellsOf(parent.row(A), parent.k, [&](u32 r) {
            if (parent.cell[r].cnt == 1) {
                const u8* p = &parent.tp[(size_t)r * 4];
                holes.emplace_back(p, p + T);
            }
        });
    }
};

// Child covering candidate on v-1 points. Seats without a useful label get random points.
template <int T>
Cover applyDeletion(const State<T>& parent, int x, int A, const Deletion<T>& d, const Fill& f, Rng& rng) {
    Cover out;
    size_t c = 0;
    for (int i = 0; i < parent.b; ++i) {
        Mask m = parent.mask[i];
        bool isCore = m.has(x);
        size_t ci = c;
        if (isCore) ++c;
        if (i == A) continue;
        if (isCore) {
            m.clear(x);
            int y = f.label.empty() ? -1 : f.label[ci];
            while (y < 0 || y == x || m.has(y)) y = (int)rng.below(parent.v);
            m.set(y);
        }
        Block blk;
        for (int p = 0; p < parent.v; ++p) if (m.has(p)) blk.push_back((u8)(p > x ? p - 1 : p));
        out.push_back(blk);
    }
    (void)d;
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}
