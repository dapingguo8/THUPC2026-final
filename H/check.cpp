#include "testlib.h"
#include <bits/stdc++.h> 
using namespace std;
#define ll long long
#define ull unsigned long long
#define ld long double
#define rep(i, x, y) for(int i = x; i <= y; ++i)
#define per(i, x, y) for(int i = x; i >= y; --i)
#define mpr make_pair
const int N = 2000010, M = 2010;
int a[M][M], c[M], u[M], v[M];
int main(int argc, char *argv[]){
	registerTestlibCmd(argc,argv);
	int opt = inf.readInt(0, 1);
	int n = inf.readInt(1, 1000000);
	int m = inf.readInt(1, 1000000);
	ll jans = ans.readLong(1, (1ll << 62) - 1, "jans");
	ll pans = ouf.readLong(1, (1ll << 62) - 1, "pans");
	if(jans != pans) quitf(_wa, "The answer is wrong");
	else if(opt == 1) quitf(_ok, "The answer is correct");
	else{
		bool qwq = 1;
		rep(i, 1, pans){
			int x = ouf.readInt(1, 1000000, "x~");
			int y = ouf.readInt(1, 1000000, "y~");
			if(x <= 0 || y <= 0 || x > n || y > n){
				qwq = 0; break;
			}
			++a[x][y];
		}
		rep(i, 1, m) c[i] = inf.readInt(1, 1000000);
		rep(i, 1, n) if(a[i][i]){ qwq = 0; break; }
		rep(i, 1, n) rep(j, i + 1, n) if(a[i][j] && a[j][i]){ qwq = 0; break; }
		rep(i, 1, n) rep(j, i + 1, n) if(a[i][j] > 1){ qwq = 0; break; }
		rep(i, 1, n) rep(j, 1, n) u[i] += a[i][j];
		rep(j, 1, n) rep(i, 1, n) v[j] += a[i][j];
		rep(i, 1, m){
			bool ok = 0;
			rep(j, 1, n) if(u[j] == c[i]){ ok = 1; break; }
			rep(j, 1, n) if(v[j] == c[i]){ ok = 1; break; }
			if(!ok){ qwq = 0; break; }
		}
		if(qwq) quitf(_ok, "The answer is correct");
		else quitf(_wa, "The answer is wrong");
	}
	return 0;
}
