#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300005;

int n, m;
int c[MAXN];
pair<int,int> edges[MAXN];

struct DSU {
    vector<int> fa;

    DSU(int n) {
        fa.resize(n + 1);
        for (int i = 1; i <= n; i++) fa[i] = i;
    }

    int find(int x) {
        if (fa[x] == x) return x;
        return fa[x] = find(fa[x]);
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) fa[x] = y;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> c[i];

    for (int i = 1; i <= n - 1; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    while (m--) {
        int l, r;
        cin >> l >> r;

        DSU dsu(n);

        // Only keep edges in [l, r]
        for (int i = l; i <= r; i++) {
            dsu.unite(edges[i].first, edges[i].second);
        }

        // Collect colors per component
        unordered_map<int, unordered_map<int, int>> comp;

        for (int i = 1; i <= n; i++) {
            int root = dsu.find(i);
            comp[root][c[i]] ^= 1;
        }

        long long ans = 0;
        for (auto &kv : comp) {
            for (auto kkv: kv.second)
                ans += kkv.second;
        }

        cout << ans << '\n';
    }

    return 0;
}