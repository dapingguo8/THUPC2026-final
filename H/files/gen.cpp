#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
const int N = 2000010;
int main(int argc, char* argv[]){
    registerGen(argc, argv, 1);
    int o = opt<int>("o");
    int n = opt<int>("n");
    if(o == 0){
        puts("0\n5 4\n3 1 4 2");
        return 0;
    }
    if(o == 1){
        int m = rnd.next(1, n - 1);
        vector<int> c(n - 1);
        for(int i = 0; i < n - 1; ++i) c[i] = i + 1;
        shuffle(c.begin(), c.end());
        puts("0");
        printf("%d %d\n", n, m);
        for(int i = 0; i < m; ++i){
            if (i < m - 1) printf("%d ", c[i]);
            else printf("%d", c[i]);
        }
        puts("");
    }
    if(o == 2){
        int m = rnd.next(1, n - 1);
        vector<int> c(n - 1);
        for(int i = 0; i < n - 1; ++i) c[i] = i + 1;
        shuffle(c.begin(), c.end());
        puts("1");
        printf("%d %d\n", n, m);
        for(int i = 0; i < m; ++i){
            if (i < m - 1) printf("%d ", c[i]);
            else printf("%d", c[i]);
        }
        puts("");
    }
    if(o == 3){
        int m = rnd.next(n - 100, n - 1);
        vector<int> c(n - 1);
        for(int i = 0; i < n - 1; ++i) c[i] = i + 1;
        shuffle(c.begin(), c.end());
        puts("0");
        printf("%d %d\n", n, m);
        for(int i = 0; i < m; ++i){
            if (i < m - 1) printf("%d ", c[i]);
            else printf("%d", c[i]);
        }
        puts("");
    }
    if(o == 4){
        int m = rnd.next(n - 10000, n - 1);
        vector<int> c(n - 1);
        for(int i = 0; i < n - 1; ++i) c[i] = i + 1;
        shuffle(c.begin(), c.end());
        puts("1");
        printf("%d %d\n", n, m);
        for(int i = 0; i < m; ++i){
            if (i < m - 1) printf("%d ", c[i]);
            else printf("%d", c[i]);
        }
        puts("");
    }
    if(o == 5){
        puts("0\n5 3\n4 1 3");
    }
    if(o == 6){
        puts("0\n2 1\n1");
    }
    return 0;
}