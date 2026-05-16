#include<cstdio>
#include<random>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
int main(int argc, char** argv){
	int T=50;
	const long long MAXN = 1000000000LL;
	printf("%d\n",T);
	for(int i=1;i<=T;++i){
		long long k=3;
		long long n=150+i;
		long long s=2;
		printf("%lld %lld %lld\n",n,k,s);
	}
	return 0;
}