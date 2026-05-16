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
int T,q;
int n,s;
bool vis[1000007];
int main()
{
	T=read(),q=read();
	int u,v;
	while(T--)
	{
		if(q==1)
		{
			n=read(),s=read();
			for(int i=1;i<n;++i)
			{
				u=read(),v=read();
				if(u==s||v==s)
				{
					printf("%d %d\n",min(u,v),max(u,v));
					fflush(stdout);
				}
				else
				{
					printf("%d %d\n",max(u,v),min(u,v));
					fflush(stdout);
				}
			}
		} 
		else
		{
			n=read();
			for(int i=1;i<=n;++i)
			vis[i]=0;
			int cnt=0,ans=0,ans1=0,ans2=0;
			for(int i=1;i<n;++i)
			{
				u=read(),v=read();
				if(u>v)
				vis[u]=vis[v]=1;
				else
				{
					++cnt;
					if(cnt==1)
					ans1=u,ans2=v;
					else if(cnt==2)
					{
						if(u==ans1||u==ans2)
						ans=u;
						else
						ans=v;
					}
				}
			}
			if(cnt==1)
			{
				for(int i=1;i<=n;++i)
				{
					if(!vis[i])
					ans=i; 
				}
			}
			else if(cnt==0)
			ans=n+1;
			printf("%d\n",ans);
			fflush(stdout);
		}
	}
	return 0;
}