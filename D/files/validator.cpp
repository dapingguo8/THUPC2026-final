#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> fa;

    DSU(int n) {
        fa.resize(n + 1);
        for (int i = 1; i <= n; i++) fa[i] = i;
    }

    int find(int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        fa[x] = y;
        return true;
    }
};

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // -------------------------
    // Read n, m
    // -------------------------
    int n = inf.readInt(2, 100000, "n");
    inf.readSpace();
    int m = inf.readInt(1, 300000, "m");
    inf.readEoln();

    // -------------------------
    // Read colors
    // -------------------------
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) {
        c[i] = inf.readInt(1, n, format("c[%d]", i));
        if (i < n) inf.readSpace();
    }
    inf.readEoln();

    // -------------------------
    // Read edges
    // -------------------------
    DSU dsu(n);

    for (int i = 1; i <= n - 1; i++) {
        int u = inf.readInt(1, n, format("u[%d]", i));
        inf.readSpace();
        int v = inf.readInt(1, n, format("v[%d]", i));
        inf.readEoln();

        ensuref(u != v, "Self-loop at edge %d", i);

        // check no cycle
        ensuref(dsu.unite(u, v), "Graph is not a tree (cycle detected at edge %d)", i);
    }

    // check connectivity
    int root = dsu.find(1);
    for (int i = 2; i <= n; i++) {
        ensuref(dsu.find(i) == root, "Graph is not connected");
    }

    // -------------------------
    // Read queries
    // -------------------------
    int E = n - 1;

    for (int i = 1; i <= m; i++) {
        int l = inf.readInt(1, E, format("l[%d]", i));
        inf.readSpace();
        int r = inf.readInt(l, E, format("r[%d]", i));
        inf.readEoln();
    }

    inf.readEof();
    return 0;
}