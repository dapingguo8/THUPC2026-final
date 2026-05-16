#include<cstdio>
#include<random>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
int main(int argc, char** argv){
	int T=10;
	const long long MAXN = 10000000000LL;
	printf("%d\n",T);
	for(int i=1;i<=T;++i){
		long long k=1;
		long long n=900000000+i;
		long long s=2*i+1;
		printf("%lld %lld %lld\n",n,k,s);
	}
	return 0;
}