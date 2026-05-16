#include<bits/stdc++.h>
#include "testlib.h"
using namespace std;
typedef long long ll;
int t,n,sumn,a[509];
void work(int pos){
	a[pos + 1] += 1,swap(a[pos],a[pos + 1]);
}
int main(int argc,char *argv[]){
	registerTestlibCmd(argc,argv);
	t = inf.readInt(1,10,"t");
	for (int o = 1;o <= t;o += 1){
	    setTestCase(o);
		n = inf.readInt(2,500,"n");
		for (int i = 1;i <= n;i += 1) a[i] = inf.readInt(1,1'000'000'000,"a_i");
		int x = ans.readInt(-1,n * n - n,"x");
		int y = ouf.readInt(-1,n * n - n,"y");
		if (x == -1){
			if (y != -1) quitf(_wa,"Wrong answer.");
			continue;
		}
		for (int i = 0;i < x;i += 1) ans.readInt(1,n - 1,"_");
		if (y < 0 || y > n * n - n) quitf(_wa,"Invalid numbers of operation.");
		for (int i = 0;i < y;i += 1){
			int hh = ouf.readInt(1,n - 1,"p_i");
			if (hh < 1 || hh >= n) quitf(_wa,"Invalid operation.");
			work(hh);
		}
		for (int i = 1;i < n;i += 1) if (a[i] >= a[i + 1]) quitf(_wa,"Array is not sorted.");
	}
	quitf(_ok,"The answer is correct.");
	return 0;
}
