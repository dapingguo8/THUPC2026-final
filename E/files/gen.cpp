#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
int t,n,k,p,q;
int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int N = opt<int>("sum_n");
    int C = opt<int>("c");
    int T = opt<int>("t");
    printf("%d\n", T);
    
    auto Ns = rnd.partition(T, N, 1);

    for (int i = 0; i < T; ++i) {
    	n = Ns[i], k = rnd.next(1, n), p = rnd.next(1, C - 1), q = rnd.next(p + 1, C);
    	if (!rnd.next(0,50)) k = 1;
    	else if (!rnd.next(0,50)) k = n;
    	printf("%d %d %d %d\n",n, k, p, q);
    	for (int j = 1; j <= n; ++j) {
    		printf("%d", rnd.next(1, 1'000'000'000));
    		if (j < n) putchar(' ');
		}
		puts("");
    }
    return 0;
}
