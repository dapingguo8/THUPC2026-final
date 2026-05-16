#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
const int N = 2'000'010, M = 2'010;
bool a[N];
int main(int argc, char* argv[]){
    registerValidation(argc, argv);
    int opt = inf.readInt(0, 1, "opt");
    inf.readEoln();
    int n = inf.readInt(2, 1'000'000, "n");
    inf.readSpace();
    int m = inf.readInt(1, n - 1, "m");
    inf.readEoln();
    if(opt == 0) ensuref(n <= 2'000, "n should be at most 2000 when opt = 0");
    for(int i = 1; i <= m; ++i){
        int c = inf.readInt(1, n - 1, "c_i");
        if(i < m) inf.readSpace();
        ensuref(c < n, "c_i should be less than n");
        ensuref(!a[c], "c_i should be unique");
        a[c] = 1;
    }
    inf.readEoln();
    inf.readEof();
}