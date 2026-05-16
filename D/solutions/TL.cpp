#include <bits/stdc++.h>
using namespace std;

static inline int readInt() {
    int x = 0, c = getchar();
    while (c <= ' ') c = getchar();
    while (c > ' ') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x;
}

const int MAXN = 100000 + 5;
const int MAXM = 300000 + 5;

/*
  维护“奇数次颜色集合”：
  - 颜色范围是 1..n，n <= 1e5
  - 采用两层位集：
      顶层：每组 2048 个颜色，共不超过 49 组，用 64 位掩码足够
      底层：2048 = 32 * 64，用 32 个 uint64_t 表示
*/
const int LOW_BITS  = 11;               // 2^11 = 2048
const int LOW_SIZE  = 1 << LOW_BITS;    // 2048
const int LOW_PARTS = LOW_SIZE >> 6;    // 32
const int TOP_PARTS = 64;               // ceil(1e5 / 2048) <= 49

struct LowNode {
    int sum;                 // 这一组内奇数次颜色个数
    uint32_t hs;             // 哪些 64-bit 块非空
    uint64_t ch[LOW_PARTS];  // 32 个 64-bit

    LowNode() : sum(0), hs(0) {
        memset(ch, 0, sizeof(ch));
    }

    inline void init(int color) {
        int inner = color & (LOW_SIZE - 1);
        int part = inner >> 6;
        int bit  = inner & 63;
        sum = 1;
        hs = (1u << part);
        ch[part] = (1ull << bit);
    }
} lowSet[MAXN];

struct TopNode {
    int sum;                 // 整个连通块内奇数次颜色个数
    uint64_t hs;             // 哪些 top-group 非空
    int ch[TOP_PARTS];       // 指向对应 LowNode

    TopNode() : sum(0), hs(0) {
        memset(ch, 0, sizeof(ch));
    }
} compSet[MAXN];

inline void mergeLow(LowNode &A, const LowNode &B) {
    uint32_t h = B.hs;
    while (h) {
        int t = __builtin_ctz(h);
        h &= (h - 1);
        if (A.hs & (1u << t)) {
            A.sum -= __builtin_popcountll(A.ch[t]);
            A.ch[t] ^= B.ch[t];
            A.sum += __builtin_popcountll(A.ch[t]);
            if (!A.ch[t]) A.hs ^= (1u << t);
        } else {
            A.ch[t] = B.ch[t];
            A.hs |= (1u << t);
            A.sum += __builtin_popcountll(A.ch[t]);
        }
    }
}

inline void mergeTop(TopNode &A, const TopNode &B) {
    uint64_t h = B.hs;
    while (h) {
        int t = __builtin_ctzll(h);
        h &= (h - 1);
        if (!(A.hs & (1ull << t))) {
            A.ch[t] = B.ch[t];
            A.hs |= (1ull << t);
            A.sum += lowSet[A.ch[t]].sum;
        } else if (A.ch[t] == B.ch[t]) {
            // 回滚时会出现，异或掉整个 group
            A.sum -= lowSet[A.ch[t]].sum;
            A.ch[t] = 0;
            A.hs ^= (1ull << t);
        } else {
            A.sum -= lowSet[A.ch[t]].sum;
            mergeLow(lowSet[A.ch[t]], lowSet[B.ch[t]]);
            A.sum += lowSet[A.ch[t]].sum;
        }
    }
}

int n, m, E;
int colorv[MAXN];
int U[MAXN], V[MAXN];

int parentDSU[MAXN], szDSU[MAXN];
vector<int> rollbackChildren;

int ansv[MAXM];

inline void initDSU() {
    rollbackChildren.clear();
    for (int i = 1; i <= n; ++i) {
        parentDSU[i] = i;
        szDSU[i] = 1;

        lowSet[i].init(colorv[i]);

        int g = colorv[i] >> LOW_BITS;
        compSet[i].sum = 1;
        compSet[i].hs = (1ull << g);
        compSet[i].ch[g] = i;
    }
}

inline int findNoCompress(int x) {
    while (parentDSU[x] != x) x = parentDSU[x];
    return x;
}

inline int findCompress(int x) {
    int r = x;
    while (parentDSU[r] != r) r = parentDSU[r];
    while (parentDSU[x] != x) {
        int p = parentDSU[x];
        parentDSU[x] = r;
        x = p;
    }
    return r;
}

inline void uniteEdge(int idx, bool saving, int &curAns) {
    int x = U[idx], y = V[idx];
    x = saving ? findNoCompress(x) : findCompress(x);
    y = saving ? findNoCompress(y) : findCompress(y);
    if (x == y) return;

    if (szDSU[x] < szDSU[y]) swap(x, y);

    curAns -= compSet[x].sum + compSet[y].sum;

    if (saving) rollbackChildren.push_back(y);

    parentDSU[y] = x;
    szDSU[x] += szDSU[y];
    mergeTop(compSet[x], compSet[y]);

    curAns += compSet[x].sum;
}

inline void rollbackDSU() {
    for (int i = (int)rollbackChildren.size() - 1; i >= 0; --i) {
        int y = rollbackChildren[i];
        int x = parentDSU[y];
        szDSU[x] -= szDSU[y];
        mergeTop(compSet[x], compSet[y]); // 再异或一次即可撤销
        parentDSU[y] = y;
    }
    rollbackChildren.clear();
}

struct Query {
    int l, r, id;
};

int BLOCK;

/*
  短询问暴力：
  只对 [l,r] 这些边涉及到的点建局部并查集
  未涉及的点全是单点连通块，各贡献 1
*/
int bruteSolve(int l, int r) {
    vector<int> verts;
    verts.reserve((r - l + 1) * 2);

    for (int i = l; i <= r; ++i) {
        verts.push_back(U[i]);
        verts.push_back(V[i]);
    }
    sort(verts.begin(), verts.end());
    verts.erase(unique(verts.begin(), verts.end()), verts.end());

    int t = (int)verts.size();

    vector<int> fa(t), sz(t, 1);
    iota(fa.begin(), fa.end(), 0);

    function<int(int)> find = [&](int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    };

    auto unite = [&](int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        fa[b] = a;
        sz[a] += sz[b];
    };

    for (int i = l; i <= r; ++i) {
        int a = lower_bound(verts.begin(), verts.end(), U[i]) - verts.begin();
        int b = lower_bound(verts.begin(), verts.end(), V[i]) - verts.begin();
        unite(a, b);
    }

    vector<pair<int,int>> buf;
    buf.reserve(t);
    for (int i = 0; i < t; ++i) {
        buf.push_back({find(i), colorv[verts[i]]});
    }
    sort(buf.begin(), buf.end());

    int oddCnt = 0;
    for (int i = 0, j; i < t; i = j) {
        j = i;
        while (j < t && buf[j] == buf[i]) ++j;
        if ((j - i) & 1) ++oddCnt;
    }

    return (n - t) + oddCnt;
}

int main() {
    n = readInt();
    m = readInt();
    E = n - 1;

    for (int i = 1; i <= n; ++i) {
        colorv[i] = readInt() - 1; // 改成 0-based
    }

    for (int i = 1; i <= E; ++i) {
        U[i] = readInt();
        V[i] = readInt();
    }

    if (E == 0) {
        while (m--) puts("1");
        return 0;
    }

    // 分块大小：按 E^2 / B + m * B 估个较合适值
    BLOCK = max(1, (int)(E / sqrt((double)max(1, m))));
    BLOCK = max(BLOCK, 180);

    int numBlocks = (E - 1) / BLOCK + 1;
    vector<vector<Query>> bucket(numBlocks);

    for (int i = 1; i <= m; ++i) {
        int l = readInt(), r = readInt();
        int bl = (l - 1) / BLOCK;
        int br = (r - 1) / BLOCK;
        if (bl == br) {
            ansv[i] = bruteSolve(l, r);
        } else {
            bucket[bl].push_back({l, r, i});
        }
    }

    for (int b = 0; b < numBlocks; ++b) {
        if (bucket[b].empty()) continue;

        int L = b * BLOCK + 1;
        int R = min(E, (b + 1) * BLOCK);

        sort(bucket[b].begin(), bucket[b].end(),
             [](const Query &a, const Query &b) {
                 return a.r < b.r;
             });

        initDSU();
        int curAns = n; // 初始所有点单独成块，每块贡献 1
        int curR = R;

        for (const auto &q : bucket[b]) {
            while (curR < q.r) {
                ++curR;
                uniteEdge(curR, false, curAns);
            }

            int savedAns = curAns;

            for (int i = R; i >= q.l; --i) {
                uniteEdge(i, true, curAns);
            }

            ansv[q.id] = curAns;

            rollbackDSU();
            curAns = savedAns;
        }
    }

    for (int i = 1; i <= m; ++i) {
        printf("%d\n", ansv[i]);
    }
    return 0;
}