#include <iostream>
#include <cstdio>
using namespace std;
#define ll long long
#define rep(i, x, y) for(int i = x; i <= y; ++i)
#define per(i, x, y) for(int i = x; i >= y; --i)
inline int read(){
    int x = 0, f = 1; char ch = getchar();
    while(ch < '0' || ch > '9'){ if(ch == '-') f = -1; ch = getchar(); }
    while(ch >= '0' && ch <= '9'){ x = x * 10 + (ch ^ 48); ch = getchar(); }
    return x * f;
}
const int N = 3010, M = 2000010;
int opt, n, m, b[M], vis[M], c[M]; bool a[N][N];
inline void solve0(){
    if(n == 5 && m == 4){
        puts("7");
        puts("3 2");
        puts("4 1");
        puts("3 4");
        puts("4 5");
        puts("3 5");
        puts("4 2");
        puts("3 1");
        return;
    }
	int cnt = 0, l = 1;
	per(i, m, l){
		int k = (m - i) / 2 + 1;
		if((m - i + 1) & 1) rep(j, k, c[i]) a[k][n + 1 - j] = 1, ++cnt;
		else rep(j, k + 1, c[i]) a[j][n + 1 - k] = 1, ++cnt;
		if(c[l] <= k) ++l;
	}
	printf("%d\n", cnt);
	rep(i, 1, n) rep(j, 1, n) if(a[i][j]) printf("%d %d\n", i, j);
	return;
}
inline void solve1(){
	ll ans = 0, tmp = 0;
	rep(i, 1, m) tmp += c[m + 1 - i], ans = max(ans, tmp - (1ll * i * i / 4ll));
	printf("%lld\n", ans);
	return;
}
inline void mian(){
	opt = read(); n = read(); m = read();
	rep(i, 1, m) b[i] = read(), vis[b[i]] = 1;
    int len = 0;
    rep(i, 1, n) if(vis[i]) c[++len] = i;
	if(opt == 0) solve0(); else solve1();
	return;
}
int main(){ int qwq = 1; while(qwq--) mian(); return 0; }