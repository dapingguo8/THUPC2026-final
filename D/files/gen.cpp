#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = opt<int>(1);
    int m = opt<int>(2);

    string treeType  = opt<string>("tree", "prufer");
    string orderType = opt<string>("order", "shuffle");
    string colorType = opt<string>("color", "random");
    string queryType = opt<string>("query", "random");

    int seed = opt<int>("seed", rnd.next());
    rnd.setSeed(seed);

    // -------------------------
    // Generate Tree
    // -------------------------
    vector<pair<int,int>> edges;

    if (treeType == "parent") {
        for (int i = 2; i <= n; i++) {
            int p = rnd.next(1, i - 1);
            edges.emplace_back(p, i);
        }
    }
    else if (treeType == "prufer") {
        vector<int> prufer(n - 2);
        for (int &x : prufer) x = rnd.next(1, n);

        vector<int> deg(n + 1, 1);
        for (int x : prufer) deg[x]++;

        set<int> leaves;
        for (int i = 1; i <= n; i++)
            if (deg[i] == 1) leaves.insert(i);

        for (int x : prufer) {
            int leaf = *leaves.begin();
            leaves.erase(leaves.begin());
            edges.emplace_back(leaf, x);
            if (--deg[x] == 1) leaves.insert(x);
        }

        int u = *leaves.begin();
        int v = *next(leaves.begin());
        edges.emplace_back(u, v);
    }
    else if (treeType == "chain") {
        for (int i = 1; i < n; i++)
            edges.emplace_back(i, i + 1);
    }
    else if (treeType == "star") {
        for (int i = 2; i <= n; i++)
            edges.emplace_back(1, i);
    }
    else if (treeType == "sqrt_binary") {
        int B = sqrt(n);
        int cur = 1;

        vector<int> heads, tails;
        while (cur <= n) {
            heads.push_back(cur), tails.push_back(min(cur + B - 1, n));
            for (int j = 1; j < B && cur + j <= n; j++) {
                edges.emplace_back(cur + j - 1, cur + j);
            }
            cur += B;
        }

        for (int i = 1; i < (int)heads.size(); i++) {
            int parent = tails[(i - 1) / 2];
            edges.emplace_back(parent, heads[i]);
        }
    }
    else if (treeType == "sqrt_star") {
        int B = sqrt(n);
        int cur = 2;

        vector<int> heads, tails;
        while (cur <= n) {
            heads.push_back(cur), tails.push_back(min(cur + B - 1, n));
            for (int j = 1; j < B && cur + j <= n; j++) {
                edges.emplace_back(cur + j - 1, cur + j);
            }
            cur += B;
        }

        for (int i = 0; i < (int)heads.size(); i++) {
            edges.emplace_back(1, heads[i]);
        }
    }
    else if (treeType == "almost_chain") {
        for (int i = 1; i < n/2; i++)
            edges.emplace_back(i, i + 1);
        
        for (int i = n/2 + 1; i <= n; i++) {
            int p = rnd.next(1, i - 1);
            edges.emplace_back(p, i);
        }
    }
    else if (treeType == "dandelion_top") {
        for (int i = 1; i < n/2; i++)
            edges.emplace_back(i, i + 1);
        for (int i = n/2 + 1; i <= n; i++) {
            int p = 1;
            edges.emplace_back(p, i);
        }
    }
    else if (treeType == "dandelion_bottom") {
        for (int i = 1; i < n/2; i++)
            edges.emplace_back(i, i + 1);
        for (int i = n/2 + 1; i <= n; i++) {
            int p = n/2;
            edges.emplace_back(p, i);
        }
    }

    // -------------------------
    // Edge Ordering
    // -------------------------
    if (orderType == "shuffle") {
        shuffle(edges.begin(), edges.end());
    }
    else if (orderType == "chain_heavy") {
        // keep as is (good for adversarial)
    }
    else if (orderType == "odd_even") {
        vector<pair<int,int>> tmp;

        int E = edges.size();

        // odds: 1-based indexing → 0,2,4,...
        for (int i = 0; i < E; i += 2) {
            tmp.push_back(edges[i]);
        }

        // evens reversed: 1,3,5,... indices → 1,3,... in 0-based
        vector<pair<int,int>> evens;
        for (int i = 1; i < E; i += 2) {
            evens.push_back(edges[i]);
        }
        reverse(evens.begin(), evens.end());

        for (auto &e : evens) tmp.push_back(e);

        edges = tmp;
    }
    // natural = do nothing

    // -------------------------
    // Colors
    // -------------------------
    vector<int> c(n + 1);

    if (colorType == "random") {
        int maxcolors = min(max(n / 5, 4), n);
        for (int i = 1; i <= n; i++)
            c[i] = rnd.next(1, maxcolors);
    }
    else if (colorType == "same") {
        for (int i = 1; i <= n; i++)
            c[i] = 1;
    }
    else if (colorType == "few") {
        int K = min(10, n);
        for (int i = 1; i <= n; i++)
            c[i] = rnd.next(1, K);
    }
    else if (colorType == "many") {
        for (int i = 1; i <= n; i++)
            c[i] = i;
        shuffle(c.begin() + 1, c.end());
    }
    else if (colorType == "medium") {
        int K = max(1, (int)sqrt(n));
        for (int i = 1; i <= n; i++)
            c[i] = rnd.next(1, K);
    }
    else if (colorType == "mixed") {
        int K = max(1, (int)sqrt(n));
        int maxcolors = min(max(n / 5, 4), n);
        int mincolors = min(20, n);
        

        for (int i = 1; i <= n; i++) {
            switch (rnd.next(0, 2)) {
                case 0: c[i] = rnd.next(1, K); break;
                case 1: c[i] = rnd.next(1, maxcolors); break;
                case 2: c[i] = rnd.next(1, mincolors); break;
                default: break;
            }
        }
    }

    // -------------------------
    // Queries
    // -------------------------
    vector<pair<int,int>> queries;

    int E = n - 1;

    auto gen_random = [&]() {
        int l = rnd.next(1, E);
        int r = rnd.next(l, E);
        return make_pair(l, r);
    };

    auto gen_sqrt = [&]() {
        int len = max(1, (int)sqrt(E));
        int l = rnd.next(1, E - len + 1);
        return make_pair(l, l + len - 1);
    };

    auto gen_full = [&]() {
        int l = rnd.next(1, max(1, E / 10));
        int r = rnd.next(max(l, E - E / 10), E);
        return make_pair(l, r);
    };

    auto gen_point = [&]() {
        int l = rnd.next(1, E);
        int r = min(E, l + rnd.next(0, 3));
        return make_pair(l, r);
    };

    for (int i = 0; i < m; i++) {
        if (queryType == "random")
            queries.push_back(gen_random());
        else if (queryType == "sqrt")
            queries.push_back(gen_sqrt());
        else if (queryType == "full")
            queries.push_back(gen_full());
        else if (queryType == "point")
            queries.push_back(gen_point());
        else if (queryType == "mixed") {
            int t = rnd.next(0, 3);
            if (t == 0) queries.push_back(gen_random());
            else if (t == 1) queries.push_back(gen_sqrt());
            else if (t == 2) queries.push_back(gen_full());
            else queries.push_back(gen_point());
        }
    }

    // -------------------------
    // Output
    // -------------------------
    println(n, m);

    for (int i = 1; i <= n; i++) {
        printf("%d%c", c[i], " \n"[i == n]);
    }

    for (auto [u, v] : edges) {
        println(u, v);
    }

    for (auto [l, r] : queries) {
        println(l, r);
    }

    return 0;
}