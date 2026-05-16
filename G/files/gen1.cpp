#include"testlib.h"
#include<cstdio>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
int main(int argc, char** argv){
	registerGen(argc, argv, 1);
	auto R=[&](long long l, long long r){
		return rnd.next(l,r);
	};
	auto P=[&](int len, bool zero=false, bool neg=false){
		long long x=R(1,len);
		if(zero&&x==1)return R(neg?-1:0,1);
		return (neg&&R(0,1)?-1:1)*R(1ll<<(x-1),(1ll<<x)-1);
	};
	int T=50;
	const long long MAXN = 1000000000LL;
	printf("%d\n",T);
	while(T--){
		long long k=P(29);
		long long n=R(MAXN/10,MAXN);
		long long z=R(0,9);
		long long s;
		int cnt=0;
		do s=R(1,n),++cnt;
		while(((s-1)%(2*k)<k)!=(z!=0)&&cnt<=100000);
		printf("%lld %lld %lld\n",n,k,s);
	}
	return 0;
}