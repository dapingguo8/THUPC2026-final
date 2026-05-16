#include<bits/stdc++.h>
using namespace std;
const int N=1010;
int n,m,Q;
int t[N][N],d[N][N],vis[N][N];
void dijkstra(int x,int y)
{
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++) d[i][j]=1e9,vis[i][j]=0;
	priority_queue<pair<int,pair<int,int>>> q;
	d[x][y]=0,q.push({0,{x,y}});
	while(q.size())
	{
		auto k=q.top().second;
		q.pop();
		int x=k.first,y=k.second;
		if(vis[x][y]) continue;
		vis[x][y]=1;
		for(int i=-1;i<=1;i++)
			for(int j=-1;j<=1;j++)
				if(!t[x+i][y+j])
				{
					int p=d[x][y]+abs(i)+abs(j)+1;
					if(d[x+i][y+j]>p) d[x+i][y+j]=p,q.push({-p,{x+i,y+j}});
				}
	}
}
int main()
{
	scanf("%d%d%d",&n,&m,&Q);
	if(n>1000)
	{
		while(1);
	}
	for(int i=1,x,y;i<=m;i++)
		scanf("%d%d",&x,&y),t[x][y]=1;
	for(int i=0;i<=n+1;i++) t[0][i]=t[n+1][i]=t[i][0]=t[n+1][0]=1;
	while(Q--)
	{
		int x1,y1,x2,y2;
		scanf("%d%d%d%d",&x1,&y1,&x2,&y2);
		dijkstra(x1,y1);
		if(!vis[x2][y2]) puts("-1");
		else printf("%d\n",d[x2][y2]);
	}
}
