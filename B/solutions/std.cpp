#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
struct tree{
	vector<pair<int,int>> to[N];
	int n,fa[N],son[N],siz[N],top[N],dep[N];
	int getfa(int x){return x==fa[x]?x:(fa[x]=getfa(fa[x]));}
	void add(int x,int y,int z)
	{
		if(getfa(x)==getfa(y)) return;
		to[x].push_back({y,z}),to[y].push_back({x,z});
		fa[fa[x]]=fa[y];
	}
	void init(int _)
	{
		n=_;
		for(int i=1;i<=n;i++) fa[i]=i;
	}
	void dfs1(int x)
	{
		siz[x]=1;
		for(auto k:to[x])
		{
			int y=k.first;
			if(y!=fa[x])
			{
				fa[y]=x,dep[y]=dep[x]+k.second,dfs1(y),siz[x]+=siz[y];
				if(siz[y]>siz[son[x]]) son[x]=y;
			}
		}
	}
	void dfs2(int x)
	{
		if(son[fa[x]]==x) top[x]=top[fa[x]];
		else top[x]=x;
		for(auto k:to[x]) if(k.first!=fa[x]) dfs2(k.first);
	}
	int get_lca(int x,int y)
	{
		while(top[x]!=top[y])
		{
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=fa[top[x]];
		}
		return dep[x]<dep[y]?x:y;
	}
	int query(int x,int y)
	{
		int z=get_lca(x,y);
		if(z==0) return -1;
//		printf("%d %d %d\n",x,y,dep[x]+dep[y]-2*dep[z]);
		return dep[x]+dep[y]-2*dep[z];
	}
	void work()
	{
		for(int i=1;i<=n;i++) fa[i]=0;
		for(int i=1;i<=n;i++)
			if(fa[i]==0) dep[i]=1,dfs1(i),dfs2(i);
	}
};
struct node{
	int l,r,id;
};
int x[N],y[N],n,m;
struct task1{
	vector<int> v[N];
	vector<node> t[N];
	tree T;
	bool okok(node x,node y)
	{
		if(x.r<y.r) swap(x,y);
		return y.r>=x.l-1;
	}
	void init()
	{
		int cnt=0;
		for(int i=1;i<=n;i++) v[i].push_back(n+1);
		for(int i=1;i<=m;i++) v[x[i]].push_back(y[i]);
		for(int i=1;i<=n;i++)
		{
			int lst=0;
			sort(v[i].begin(),v[i].end());
			for(int x:v[i])
			{
				if(x>lst+1) t[i].push_back({lst+1,x-1,++cnt});
				lst=x;
			}
		}
		for(int i=1;i<=n;i++) t[i].push_back({n+2,n+2,0});
		T.init(cnt);
		for(int i=1;i<n;i++)
		{
			int x=0,y=0;
			while(t[i][x].l<=n||t[i+1][y].l<=n)
			{
				if(okok(t[i][x],t[i+1][y])) T.add(t[i][x].id,t[i+1][y].id,1);
				if(t[i][x].r<t[i+1][y].r) x++;
				else y++;
			}
		}
		for(int i=1;i<=n;i++) t[i].pop_back();
		T.work();
	}
	int get_id(int x,int y)
	{
		int l=0,r=(int)t[x].size()-1,mid;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(t[x][mid].r<y) l=mid+1;
			else r=mid;
		}
//		printf("%d %d\n",x,y);
		if(t[x][l].l>y||t[x][l].r<y) assert(0);
		return t[x][l].id;
	}
	int query(int x1,int y1,int x2,int y2)
	{
		return T.query(get_id(x1,y1),get_id(x2,y2));
	}
}t1,t2;
struct task2{
	vector<int> v[N];
	vector<node> t[N];
	tree T;
	bool okok1(node x,node y)
	{
		if(y.r>=x.r) return x.r>=y.l-1;
		else return y.r>=x.l;
	}
	bool okok2(node x,node y)
	{
		y.l--,y.r--;
		if(y.r>x.r) swap(x,y);
		return x.l<=y.r;
	}
	void init()
	{
		int cnt=0;
		for(int i=1;i<=n;i++) v[i].push_back(i),v[i].push_back(0);
		for(int i=1;i<=n;i++) v[i+n].push_back(n+1),v[i+n].push_back(i-1);
		for(int i=1;i<=m;i++) v[x[i]+y[i]].push_back(y[i]);
		for(int i=1;i<=n*2;i++)
		{
			sort(v[i].begin(),v[i].end());
			for(int j=1;j<(int)v[i].size();j++)
				if(v[i][j-1]<v[i][j]-1) t[i].push_back({v[i][j-1]+1,v[i][j]-1,++cnt});
		}
		T.init(cnt);
		for(int i=1;i<=n*2;i++) t[i].push_back({n+2,n+2,0});
		for(int i=2;i<=n*2-1;i++)
		{
			int x=0,y=0;
			while(t[i][x].l<=n&&t[i+1][y].l<=n)
			{
				if(okok1(t[i][x],t[i+1][y])) T.add(t[i][x].id,t[i+1][y].id,1);
				if(t[i][x].r<t[i+1][y].r) x++;
				else y++;
			}
		}
		for(int i=2;i<=n*2-2;i++)
		{
			int x=0,y=0;
			while(t[i][x].l<=n&&t[i+2][y].l<=n)
			{
				if(okok2(t[i][x],t[i+2][y])) T.add(t[i][x].id,t[i+2][y].id,2);
				if(t[i][x].r<t[i+2][y].r) x++;
				else y++;
			}
		}
		for(int i=1;i<=n*2;i++) t[i].pop_back();
		T.work();
	}
	int get_id(int x,int y)
	{
		int l=0,r=(int)t[x].size()-1,mid;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(t[x][mid].r<y) l=mid+1;
			else r=mid;
		}
		if(t[x][l].l>y||t[x][l].r<y) assert(0);
		return t[x][l].id;
	}
	int query(int x1,int y1,int x2,int y2)
	{
		return T.query(get_id(x1,y1),get_id(x2,y2));
	}
}t3,t4;
int main()
{
//	freopen("maze7.in","r",stdin); 
	int Q;
	scanf("%d%d%d",&n,&m,&Q);
	for(int i=1;i<=m;i++)
		scanf("%d%d",&x[i],&y[i]);
	t1.init();
	t3.init();
	for(int i=1;i<=m;i++) swap(x[i],y[i]);
	t2.init();
	for(int i=1;i<=m;i++) swap(x[i],y[i]),x[i]=n-x[i]+1;
	t4.init();
	while(Q--)
	{
		int x1,y1,x2,y2;
		scanf("%d%d%d%d",&x1,&y1,&x2,&y2);
//		puts("---");
		int s1=t1.query(x1,y1,x2,y2);
		if(s1==-1)
		{
			puts("-1");
			continue;
		}
		int s2=t2.query(y1,x1,y2,x2);
		int s3=t3.query(x1+y1,y1,x2+y2,y2);
		int s4=t4.query((n-x1+1)+y1,y1,(n-x2+1)+y2,y2);
		int ans=s1+s2+(s3+s4)/2;
		printf("%d\n",ans);
	}
}
