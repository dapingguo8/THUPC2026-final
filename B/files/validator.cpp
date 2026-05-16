#include "testlib.h"
#include<bits/stdc++.h>
using namespace std;
int rd(int n,char *s)
{
	return inf.readInt(1,n,s);
}
set<pair<int,int>> t;
void add(int x,int y){t.insert({x,y});}
int main(int argc, char* argv[]) {
	registerValidation(argc,argv);
	int n=rd(1e5,"n"),m=rd(3e5,"m"),Q=rd(3e5,"Q");
	for(int i=0;i<=n+1;i++)
		add(i,0),add(0,i),add(i,n+1),add(n+1,i);
	for(int i=1;i<=m;i++)
	{
		int x=rd(n,"x"),y=rd(n,"y");
		if(t.count({x,y})) assert(0);
		add(x,y);
	}
	while(Q--)
	{
		int x1=rd(n,"x1"),y1=rd(n,"y1"),x2=rd(n,"x2"),y2=rd(n,"y2");
		if(t.count({x1,y1})||t.count({x2,y2})||(x1==x2&&y1==y2)) assert(0);
	}
}