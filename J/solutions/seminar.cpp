#include<iostream>
#include<cstdio>
#include<bitset>
#include<algorithm>
#include<vector>
#define N 3000
#define mod 1000000007
using namespace std;
int read()
{
	char c=0;
	int sum=0;
	while (c<'0'||c>'9') c=getchar();
	while ('0'<=c&&c<='9') sum=sum*10+c-'0',c=getchar();
	return sum;
}
int n,q,scnt,pw2[N+1],ans[N+1],tans[N+1],dque[N+1],leng,num[N+1],p[N+1],cnt[N+1],sp[N+1],rk[N+1],l[N+1],r[N+1];
char c[N+1][N+1],cs[N+1][N+1];
vector<int>E[N+1];
bitset<N+1>B[N+1];
bitset<N+1>st[N+1];
void add(int x,int y)
{
	E[x].push_back(y),E[y].push_back(x);
	return;
}
bool cmp(int x,int y)
{
	return cnt[x]>cnt[y];
}
bool cmp2(int x,int y)
{
	for (int i=1;i<=q;++i)
		if (st[x][i]!=st[y][i])
			return st[x][i]<st[y][i];
	return 0;
}
void insert(bitset<N+1>w)
{
	for (int i=1;i<=leng;++i)
		if (w[dque[i]])
		{
			if (st[i][dque[i]]) w^=st[i];
			else
			{
				st[i]=w,scnt++;
				break;
			}
		}
	return;
}
void solve(int tl,int tr,vector<int>v,vector<bitset<N+1>>w)
{
	if (v.empty()) return;
	if (tl==tr)
	{
		bool op=0;
		for (int i=0;i<w.size();++i) op|=w[i][tl];
		if (!op)
		{
			for (int i=0;i<v.size();++i) ans[v[i]]=cs[v[i]][sp[tl]]=='0'?0:-1;
		}
		else
		{
			for (int i=0;i<v.size();++i) ans[v[i]]=1;
		}
		return;
	}
	int mid=(tl+tr)>>1,sl=mid+1,sr=mid,ps=0;
	vector<int>tA;
	vector<int>tB;
	bitset<N+1>res;
	vector<bitset<N+1>>sw;
	leng=scnt=0;
	for (int i=0;i<v.size();++i)
	{
		if (r[v[i]]<=mid) tA.push_back(v[i]);
		else if (l[v[i]]>=mid+1) tB.push_back(v[i]);
		else
		{
			while (sl>l[v[i]]) dque[++leng]=--sl;
			while (sr<r[v[i]]) dque[++leng]=++sr;
			num[i]=leng;
		}
	}
	while (sl>tl) dque[++leng]=--sl;
	while (sr<tr) dque[++leng]=++sr;
	for (int i=1;i<=leng;++i) st[i].reset();
	for (int i=0;i<w.size();++i) insert(w[i]);
	if (scnt==tr-tl+1)
	{
		for (int i=0;i<v.size();++i) ans[v[i]]=r[v[i]]-l[v[i]]+1;
		return;
	}
	scnt=0;
	for (int i=0;i<v.size();++i)
		if (l[v[i]]<=mid&&mid+1<=r[v[i]])
		{
			while (ps<num[i])
			{
				++ps;
				if (st[ps][dque[ps]]) ++scnt;
			}
			for (int j=1;j<=num[i];++j) res[dque[j]]=cs[v[i]][sp[dque[j]]]=='1';
			for (int j=1;j<=num[i];++j)
				if (res[dque[j]]&&st[j][dque[j]])
					res=res^st[j];
			ans[v[i]]=scnt;
			for (int j=1;j<=num[i];++j)
				if (res[dque[j]])
					ans[v[i]]=-1;
		}
	for (int i=1;i<=leng;++i)
		if (st[i][dque[i]])
			sw.push_back(st[i]);
	solve(tl,mid,tA,sw),solve(mid+1,tr,tB,sw);
	return;
}
int main()
{
	vector<int>v;
	vector<bitset<N+1>>w;
	bitset<N+1>tB;
	int x,y;
	string s;
	pw2[0]=1;
	for (int i=1;i<=N;++i) pw2[i]=2ll*pw2[i-1]%mod;
	n=read(),q=read();
	for (int i=1;i<=n;++i)
	{
		getline(cin,s);
		for (int j=i+1;j<=n;++j)
			if (s[j-1]=='1')
				B[i][i].flip(),B[i][j].flip(),B[j][i].flip(),B[j][j].flip();
	}
	for (int i=1;i<=q;++i)
	{
		getline(cin,s),p[i]=i;
		for (int j=1;j<=n;++j)
		{
			c[i][j]=s[j-1],cnt[i]+=(c[i][j]!='?');
			if (c[i][j]!='?'&&B[j][j]) c[i][j]^='0'^'1';
		}
	}
	sort(p+1,p+q+1,cmp);
	for (int i=1;i<=q;++i)
		for (int j=1;j<=n;++j)
			cs[i][j]=c[p[i]][j];
	for (int i=1;i<=q;++i)
		for (int j=1;j<=n;++j)
			if (cs[i][j]!='?')
				st[j][i]=1;
	for (int i=1;i<=n;++i) sp[i]=i;
	sort(sp+1,sp+n+1,cmp2);
	for (int i=1;i<=q;++i)
	{
		for (int j=1;j<=n;++j)
			if (cs[i][sp[j]]!='?')
			{
				if (!l[i]) l[i]=j;
				r[i]=j;
			}
		if (!r[i]) ans[i]=0;
		else v.push_back(i);
	}
	for (int i=1;i<=n;++i)
	{
		for (int j=1;j<=n;++j) tB[j]=B[i][sp[j]];
		w.push_back(tB);
	}
	reverse(v.begin(),v.end()),solve(1,n,v,w);
	for (int i=1;i<=q;++i) tans[p[i]]=ans[i];
	for (int i=1;i<=q;++i)
	{
		if (tans[i]==-1) puts("0");
		else printf("%d\n",pw2[n-tans[i]]);
	}
	return 0;
}
