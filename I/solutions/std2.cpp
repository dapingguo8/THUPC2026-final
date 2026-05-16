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
int n;
int a[1000007];
int Op[1000007];
int cnt=0;
inline void Swap(int p)
{
	Op[++cnt]=p;
	++a[p+1];
	swap(a[p],a[p+1]);
}
inline void Output()
{
	printf("%d\n",cnt);
	if(cnt>=0)
	{
		for(int i=2;i<=n;++i)
		assert(a[i]>a[i-1]);
		for(int i=1;i<=cnt;++i)
		printf("%d ",Op[i]);
		puts("");
	}
}
int b[7];
int c[7];
int d[17];
inline bool check(int k,int len)
{
	for(int i=1;i<=len;++i)
	c[i]=b[i];
	for(int i=1;i<=k;++i)
	{
		int p=d[i];
		++c[p+1];
		swap(c[p],c[p+1]);
	}
	for(int i=2;i<=len;++i)
	{
		if(c[i]<=c[i-1])
		return 0;
	}
	return 1;
}
int dfs(int x,int len)
{
	
	if(check(x-1,len))
	return x;
	
	if(x>len*len-len)
	return 0;
	for(int i=1;i<len;++i)
	{
		d[x]=i;
		int k=dfs(x+1,len);
		if(k)
		return k;
	}
	return 0;
}
inline void Solve(int l)
{
	if(n-l+1<=4)
	{
		int len=n-l+1;
		for(int i=1;i<=len;++i)
		b[i]=a[l+i-1];
		int k=dfs(1,len);
		if(k)
		{
			for(int i=1;i<k;++i)
			Swap(l+d[i]-1);
			return; 
		}
		else
		{
			cnt=-1;
			return;
		}	
	}
	else
	{
		int p=l;
		for(int i=l+1;i<=n;++i)
		{
			if(a[i]+i<a[p]+p)
			p=i;
		}
		for(int i=p-1;i>=l;--i)
		Swap(i);
		if(p==n-1)
		{
			Swap(p);
			Swap(p);
			Swap(p);
			Swap(p);
		}
		else
		{
			for(int i=p+1;i<=n;i+=2)
			{
				if(n-i+1==3)
				{
					Swap(i+1);
					Swap(i);
					Swap(i+1);
					Swap(i);
					Swap(i+1);
					Swap(i);
					break;
				}
				else
				{
					Swap(i);
					Swap(i);
					Swap(i);
					Swap(i);
				}
				
			}
		}
		Solve(l+1);
	}
}
int main()
{
	T=read();
	while(T--)
	{
		n=read();
		cnt=0;
		for(int i=1;i<=n;++i)
		a[i]=read();
		Solve(1);
		Output();
	}
	return 0;
} 