#include<bits/stdc++.h>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
namespace io{
	int F(){
		int n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
	long long G(){
		long long n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
}
int main(){
	int T=io::F();
	while(T--){
		long long n=io::G();
		std::vector<long long> factor;
		for(long long i=1;i*i<=n;++i){
			if(n%i==0){
				factor.push_back(i);
				if(i*i!=n){
					factor.push_back(n/i);
				}
			}
		}
		int cnt=0;
		for(auto oneone: factor){
			for(int p=1;(1ll<<p+1)-1<=oneone;++p){
				long long ans;
				if(p==1){
					ans = oneone-1;
				}
				else{
					int r = powl(oneone, 1.0/p);
					bool ok=0;
					for(int l=2,mid=l+r>>1;l<=r;mid=l+r>>1){
						long long sum=1;
						long long b=1;
						for(int i=1;i<=p;++i){
							b*=mid;
							sum+=b;
							if(sum>oneone){
								break;
							}
						}
						if(sum==oneone){
							ans=mid;
							ok=1;
							break;
						}
						if(sum<oneone){
							l=mid+1;
						}
						if(sum>oneone){
							r=mid-1;
						}
					}
					if(!ok){
						continue;
					}
				}
				long long y = n/oneone;
				int h=0;
				bool ok=1;
				while(y){
					long long now = y%ans;
					if(now!=0&&h!=0){
						ok=0;
						break;
					}
					y/=ans;
					h=(h+1)%(p+1);
				}
				cnt+=ok;
			}
		}
		printf("%d\n",cnt);
	}
	return 0;
}