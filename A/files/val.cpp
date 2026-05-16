#include <bits/stdc++.h>
#include "testlib.h"
 
using namespace std;
 
int main(int argc, char *argv[]) {
    registerValidation(argc, argv);
    int t=inf.readInt(1,1000,"t");
    inf.readEoln();
    long long sum=0;
    for (int i = 1; i <= t; i++){
        setTestCase(i);
        sum+=inf.readLong(1ll,1'000'000'000'000ll,"n");
        ensuref(sum<=1'000'000'000'000ll, "The sum of n must not exceed 10^12.");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}