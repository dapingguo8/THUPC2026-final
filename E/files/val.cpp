#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int N = 100'000;
const int T = 10'000;
const int C = 1'000'000'000;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, T, "t");
    inf.readEoln();
    int sum_n = 0;
    for (int tt = 0; tt < t; ++tt) {
        setTestCase(tt + 1);
        int n = inf.readInt(1, N, "n");
        inf.readSpace();
        int k = inf.readInt(1, n, "k");
        inf.readSpace();
        int p = inf.readInt(1, C - 1, "~p~");
        inf.readSpace();
        int q = inf.readInt(p + 1, C, "~q~");
        sum_n += n;
        ensuref(sum_n <= N, "sum of n shouldn't be more than 100'000");
        inf.readEoln();
        auto a = inf.readInts(n, 1, C, "~a~");
        inf.readEoln();
    }
    inf.readEof();
}
