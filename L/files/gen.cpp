#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

const int MAX_SUM_N = 200000;
const int MAX_T = 20000;

vector<int> generateDistinct(int n, int lb, int ub) {
    ensuref(lb <= ub, "invalid range [%d, %d]", lb, ub);
    ensuref(1LL * ub - lb + 1 >= n, "range [%d, %d] is too small for %d distinct values", lb, ub, n);
    unordered_set<int> s;
    s.reserve((size_t)n * 2 + 1);
    s.max_load_factor(0.7f);
    vector<int> res(n);
    for (int i = 0; i < n; i++) {
        int x = rnd.next(lb, ub);
        while (s.find(x) != s.end()) x = rnd.next(lb, ub);
        s.insert(x);
        res[i] = x;
    }
    return res;
}

vector<int> parseTaskSpec(const string& spec) {
    vector<int> tasks;
    string cur;
    auto flushToken = [&](const string& token) {
        if (token.empty()) return;
        size_t dash = token.find('-');
        if (dash == string::npos) {
            int v = stoi(token);
            ensuref(1 <= v && v <= 8, "task id %d is out of range [1, 8]", v);
            tasks.push_back(v);
        } else {
            int l = stoi(token.substr(0, dash));
            int r = stoi(token.substr(dash + 1));
            ensuref(1 <= l && l <= r && r <= 8, "bad task range %s", token.c_str());
            for (int v = l; v <= r; ++v) tasks.push_back(v);
        }
    };
    for (char ch : spec) {
        if (ch == ',') {
            flushToken(cur);
            cur.clear();
        } else if (!isspace(static_cast<unsigned char>(ch))) {
            cur.push_back(ch);
        }
    }
    flushToken(cur);
    ensuref(!tasks.empty(), "empty task specification");
    return tasks;
}

pair<vector<int>, vector<int>> generateCase(int taskid, int n, int lim) {
    vector<int> x(n), y(n);

    if (taskid == 1) {
        vector<int> xx = generateDistinct(n, -lim, lim);
        vector<int> yy = generateDistinct(n, -lim, lim);
        for (int i = 0; i < n; i++) x[i] = xx[i], y[i] = yy[i];
    } else if (taskid <= 5) {
        int m = max(1, (int)pow((double)n, (taskid & 2) ? 0.66 : 0.33));
        vector<int> div = generateDistinct(m, 1, n);
        vector<int> divx = generateDistinct(m, -lim, lim - n);
        vector<int> divy = generateDistinct(m, -lim, lim - n);
        vector<int> xx, yy;
        sort(div.begin(), div.end());
        sort(divx.begin(), divx.end());
        sort(divy.begin(), divy.end());
        for (int i = 0; i < m; i++) {
            divx[i] += div[i];
            divy[i] += div[i];
            xx.push_back(divx[i]);
            yy.push_back(divy[i]);
        }
        for (int i = 0; i <= m; i++) {
            int lbx = (i == 0 ? -lim : divx[i - 1] + 1);
            int ubx = (i == m ? lim : divx[i] - 1);
            int lby = (i == 0 ? -lim : divy[i - 1] + 1);
            int uby = (i == m ? lim : divy[i] - 1);
            int siz = (i == m ? n : div[i] - 1) - (i == 0 ? 0 : div[i - 1]);
            vector<int> tx = generateDistinct(siz, lbx, ubx);
            vector<int> ty = generateDistinct(siz, lby, uby);
            for (int j = 0; j < siz; j++) {
                xx.push_back(tx[j]);
                yy.push_back(ty[j]);
            }
        }
        ensuref((int)xx.size() == n, "internal error: bad x count");
        ensuref((int)yy.size() == n, "internal error: bad y count");
        for (int i = 0; i < n; i++) x[i] = xx[i], y[i] = yy[i];
        if (taskid >= 4) {
            for (int i = 0; i < n; i++) y[i] = -y[i];
        }
    } else if (taskid <= 7) {
        vector<int> xx = generateDistinct(n, -lim, lim);
        vector<int> yy = generateDistinct(n, -lim, lim);
        sort(xx.begin(), xx.end());
        sort(yy.begin(), yy.end());
        for (int i = 0; i < n; i++) x[i] = xx[i], y[i] = yy[i];
        if (taskid == 7) {
            for (int i = 0; i < n; i++) y[i] = -y[i];
        }
    } else if (taskid == 8) {
        vector<int> xx = generateDistinct(n, 1, lim - 1);
        for (int i = 0; i < n; i++) {
            x[i] = xx[i] * (rnd.next(0, 1) * 2 - 1);
            y[i] = (lim - xx[i]) * (rnd.next(0, 1) * 2 - 1);
        }
    } else {
        ensuref(false, "unsupported task id %d", taskid);
    }

    return {x, y};
}

int main(int argc, char **argv) {
    registerGen(argc, argv, 1);
    ensuref(argc >= 4, "usage: gen T sumN lim [taskSpec]");

    int T = atoi(argv[1]);
    int sumN = atoi(argv[2]);
    int lim = atoi(argv[3]);
    string taskSpec = (argc >= 5 ? argv[4] : "1-8");

    ensuref(1 <= T && T <= MAX_T, "T must be in [1, %d]", MAX_T);
    ensuref(3 * T <= sumN && sumN <= MAX_SUM_N, "sumN must satisfy 3*T <= sumN <= %d", MAX_SUM_N);
    ensuref(lim >= sumN, "lim should be at least sumN to keep all task families feasible");

    vector<int> taskPool = parseTaskSpec(taskSpec);
    vector<int> ns(T, 3);
    int rem = sumN - 3 * T;
    while (rem--) ns[rnd.next(0, T - 1)]++;
    for (int i = T - 1; i > 0; --i) swap(ns[i], ns[rnd.next(0, i)]);

    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        int n = ns[tc];
        int taskid = taskPool[rnd.next(0, (int)taskPool.size() - 1)];
        auto [x, y] = generateCase(taskid, n, lim);

        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        for (int i = n - 1; i > 0; --i) swap(id[i], id[rnd.next(0, i)]);

        printf("%d\n", n);
        for (int i = 0; i < n; ++i) {
            int j = id[i];
            printf("%d %d\n", x[j], y[j]);
        }
    }
    return 0;
}