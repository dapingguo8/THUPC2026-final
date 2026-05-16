#include "testlib.h"
#include<bits/stdc++.h>
using namespace std;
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
int main(int argc, char **argv)
{
    registerValidation(argc, argv);
	int n=inf.readInt(1, 100'000, "n");
	inf.readSpace();
	int m=inf.readInt(1, 300'000, "m");
	inf.readSpace();
	int Q=inf.readInt(1, 300'000, "q");
	inf.readEoln();
	for(int i=0;i<=n+1;i++)
		add(i,0),add(0,i),add(i,n+1),add(n+1,i);
	for(int i=1;i<=m;i++)
	{
		int x=inf.readInt(1, n, "x");
		inf.readSpace();
		int y=inf.readInt(1, n, "y");
		if(t.count({x,y})) ensuref(false, "Duplicated points.");
		t.insert({x,y}); 
		inf.readEoln();
	}
	dfs(0,0);
	ensuref(t.size()==vis.size(), "The barriers are not connected.");
	int cnt = 1;
	while(Q--)
	{
	    setTestCase(cnt);
	    cnt++;
		int x1=inf.readInt(1,n,"u");
		inf.readSpace();
		int y1=inf.readInt(1,n,"v");
		inf.readSpace();
		int x2=inf.readInt(1,n,"p");
		inf.readSpace();
		int y2=inf.readInt(1,n,"q");
		inf.readEoln();
		if(t.count({x1,y1})||t.count({x2,y2})) ensuref(false, "Starting or ending points can't be barriers.");
	}
	inf.readEof();
	return 0;
}
