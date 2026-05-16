#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

const int INF = 1000'000'000;
const int MAX_T = 20'000;
const int MAX_SUM_N = 200'000;

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, MAX_T, "t");
    inf.readEoln();

    int sumN = 0;
    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        int n = inf.readInt(3, MAX_SUM_N, "n");
        inf.readEoln();
        sumN += n;
        ensuref(sumN <= MAX_SUM_N, "sum of n exceeds %d after case %d", MAX_SUM_N, tc);

        unordered_set<int> sx, sy;
        sx.reserve((size_t)n * 2);
        sy.reserve((size_t)n * 2);
        sx.max_load_factor(0.7f);
        sy.max_load_factor(0.7f);

        for (int i = 0; i < n; ++i) {
            int x = inf.readInt(-INF, INF, "x");
            inf.readSpace();
            int y = inf.readInt(-INF, INF, "y");
            inf.readEoln();
            ensuref(sx.insert(x).second, "Duplicate x-coordinates.");
            ensuref(sy.insert(y).second, "Duplicate y-coordinates.");
        }
    }

    inf.readEof();
    return 0;
}