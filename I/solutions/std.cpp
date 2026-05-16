#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t,n,tmp[9],a[509];
vector <ll> ans;
inline ll read(){
	ll s = 0,w = 1;
	char ch = getchar();
	while (ch > '9' || ch < '0'){ if (ch == '-') w = -1; ch = getchar();}
	while (ch <= '9' && ch >= '0') s = (s << 1) + (s << 3) + (ch ^ 48),ch = getchar();
	return s * w;
}
void work(ll pos){a[pos + 1] += 1,swap(a[pos],a[pos + 1]),ans.emplace_back(pos);}
void add2(ll pos){for (ll i = 0;i < 4;i += 1) work(pos);}
void add3(ll pos){for (ll i = 0;i < 3;i += 1) work(pos + 1),work(pos);}
bool judge3(){return tmp[1] < tmp[2] && tmp[2] < tmp[3];}
bool judge4(){return tmp[1] < tmp[2] && tmp[2] < tmp[3] && tmp[3] < tmp[4];}
void bf4(){
	assert(n >= 4);
	for (ll i = 1;i <= 4;i += 1) tmp[i] = a[n + i - 4];
	if (judge4()) return;
	for (ll i = 0;i < 531441;i += 1){
		ll now = i;
		for (ll j = 0;j < 12;j += 1){
			if (now % 3 == 2) tmp[4] += 1,swap(tmp[3],tmp[4]);
			else if (now % 3 == 1) tmp[3] += 1,swap(tmp[2],tmp[3]);
			else tmp[2] += 1,swap(tmp[1],tmp[2]);
			if (judge4()){
				now = i;
				for (ll k = 0;k <= j;k += 1) work(n + now % 3 - 3),now /= 3;
				return;
			}
			now /= 3;
		}
		for (ll j = 1;j <= 4;j += 1) tmp[j] = a[n + j - 4];
	}
}
bool bf3(){
	assert(n == 3);
	for (ll i = 1;i <= 3;i += 1) tmp[i] = a[n + i - 3];
	if (judge3()) return 1;
	for (ll i = 0;i < 64;i += 1){
		for (ll j = 0;j < 6;j += 1){
			if (i & (1 << j)) tmp[3] += 1,swap(tmp[2],tmp[3]);
			else tmp[2] += 1,swap(tmp[1],tmp[2]);
			if (judge3()){
				for (ll k = 0;k <= j;k += 1) work(n + ((i >> k) & 1) - 2);
				return 1;
			}
		}
		for (ll j = 1;j <= 3;j += 1) tmp[j] = a[n + j - 3];
	}
	return 0;
} 
int main(){
	t = read();
	while (t --){
		n = read(),ans.clear();
		for (ll i = 1;i <= n;i += 1) a[i] = read();
		if (n == 2){
			if (a[1] < a[2]) puts("0"),puts("");
			else if (a[1] > a[2] + 1) puts("1"),puts("1");
			else puts("-1");
			continue;
		}
		if (n == 3){
			if (bf3()){
				printf("%lld\n",(ll) ans.size());
				for (auto x : ans) printf("%lld ",x);
				puts(""); 
			}
			else puts("-1");
			continue;
		}
		for (ll i = 1;i <= n - 4;i += 1){
			ll pos = i;
			for (ll j = i;j <= n;j += 1) if (a[j] + j < a[pos] + pos) pos = j;
			for (ll j = pos - 1;j >= i;j -= 1) work(j);
			if (pos == n) continue;
			if (pos == n - 1){add2(n - 1); continue;} 
			if ((n - pos) & 1){
				for (ll j = pos + 1;j <= n - 4;j += 2) add2(j);
				add3(n - 2);
			}
			else{
				for (ll j = pos + 1;j <= n - 1;j += 2) add2(j);
			}
		}
		bf4();
		printf("%lld\n",(ll) ans.size());
		for (auto x : ans) printf("%lld ",x);
		puts(""); 
	}
	return 0;
}
