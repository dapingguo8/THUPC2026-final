#include<bits/stdc++.h>
using namespace std;
int rd(int l,int r)
{
	int x;
	scanf("%d",&x);
	assert(l<=x&&x<=r);
	return x;
}
set<pair<int,int>> t,vis;
void add(int x,int y){t.insert({x,y});}
void dfs(int x,int y)
{
	vis.insert({x,y});
	for(int dx=-1;dx<=1;dx++)
		for(int dy=-1;dy<=1;dy++)
			if(abs(dx)+abs(dy)==1)
			{
				if(t.count({x+dx,y+dy})&&!vis.count({x+dx,y+dy}))
					dfs(x+dx,y+dy);
			}
}
int main()
{
	int n=rd(1,1e5),m=rd(1,3e5),Q=rd(1,3e5);
	for(int i=0;i<=n+1;i++)
		add(i,0),add(0,i),add(i,n+1),add(n+1,i);
	for(int i=1;i<=m;i++)
	{
		int x=rd(1,n),y=rd(1,n);
		if(t.count({x,y})) assert(0);
		t.insert({x,y}); 
	}
	dfs(0,0);
	assert(t.size()==vis.size());
	while(Q--)
	{
		int x1=rd(1,n),y1=rd(1,n),x2=rd(1,n),y2=rd(1,n);
		if(t.count({x1,y1})||t.count({x2,y2})) assert(0);
	}
	return 0;
}
