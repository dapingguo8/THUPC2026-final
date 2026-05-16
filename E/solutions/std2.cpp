#include <bits/stdc++.h>
using namespace std;
inline int read()
{
	int s=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')
	{
		if(c=='-')
		f=-1;
		c=getchar(); 
	}
	while(c>='0'&&c<='9')
	{
		s=s*10+c-'0';
		c=getchar();
	}
	return s*f;
}
int T;
int n,k,p,q;
int a[1000007];
long long sum1[1000007],sum2[1000007],sum[1000007];
int main()
{
	T=read();
	while(T--)
	{
		n=read(),k=read(),p=read(),q=read();
		for(int i=1;i<=n;++i)
		a[i]=read(),sum1[i]=sum1[i-1]+((a[i]%q)%p),sum2[i]=sum2[i-1]+a[i]%p,sum[i]=sum[i-1]+min(a[i]%p,(a[i]%q)%p);
		long long ans=1e18;
		for(int i=k;i<=n;++i)
		ans=min(ans,min(sum1[i]-sum1[i-k],sum2[i]-sum2[i-k])+sum[i-k]+sum[n]-sum[i]);
		printf("%lld\n",ans);
	}
	return 0;
} 