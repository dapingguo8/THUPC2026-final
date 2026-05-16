#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int N = 500;
const int T = 10;
const int C = 1'000'000'000;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, T, "t");
    inf.readEoln();
    int sum_n = 0;
    for (int tt = 0; tt < t; ++tt) {
        setTestCase(tt + 1);
        int n = inf.readInt(2, N, "n");
        sum_n += n;
        ensuref(sum_n <= N, "sum of n shouldn't be more than 500");
        inf.readEoln();
        auto a = inf.readInts(n, 1, C, "a_i~");
        inf.readEoln();
    }
    inf.readEof();
}
