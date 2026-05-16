#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t,n,k,p,q,x,ans;
inline ll read(){
	ll s = 0,w = 1;
	char ch = getchar();
	while (ch > '9' || ch < '0'){ if (ch == '-') w = -1; ch = getchar();}
	while (ch <= '9' && ch >= '0') s = (s << 1) + (s << 3) + (ch ^ 48),ch = getchar();
	return s * w;
}
int main(){
	t = read();
	while (t --){
		n = read(),k = read(),p = read(),q = read(),ans = 0;
		for (ll i = 1;i <= n;i += 1) x = read(),ans += min(x % p,x % q % p);
		printf("%lld\n",ans);
	}
	return 0;
}