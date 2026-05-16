#include <bits/stdc++.h>
#include "testlib.h"
 
using namespace std;
 
int main(int argc, char *argv[]) {
    registerValidation(argc, argv);
    int t = inf.readInt(1, 1'000, "t");
    int sum_n = 0;
    inf.readEoln();
    for (int _ = 1; _ <= t; _++){
        setTestCase(_);
        int n = inf.readInt(6, 100'000, "n");
        sum_n += n;
        ensuref(sum_n <= 100'000, "The number of n for all tests must not exceed 100,000.");
        inf.readEoln();
        for(int i=3; i<=n; i++){
            inf.readInt(1, 1000'000'000, format("a_%d", i));
            if(i != n) inf.readSpace();
            else inf.readEoln();
        }
    }
    inf.readEof();
    return 0;
}