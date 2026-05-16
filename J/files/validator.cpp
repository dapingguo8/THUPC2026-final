#include "testlib.h"
#include <bits/stdc++.h>
#define N 3000
using namespace std;
bitset<N+1>B[N+1];
char c[N+1][N+1];
int main(int argc, char* argv[])
{
    registerValidation(argc, argv);
    int n=inf.readInt(1,3000,"n");
    inf.readSpace();
    int q=inf.readInt(1,3000,"q");
    inf.readEoln();
	for (int i=1;i<=n;++i)
	{
		string s=inf.readToken("[01]{"+to_string(n) +"}");
		inf.readEoln();
		ensuref(s.length()==n,"OPPS");
		for (int j=1;j<=n;++j) c[i][j]=s[j-1];
	}
	for (int i=1;i<=n;++i) ensuref(c[i][i]=='0',"OPPS");
	for (int i=1;i<=n;++i)
		for (int j=i+1;j<=n;++j)
			ensuref(c[i][j]==c[j][i],"OPPS");
    for (int i=1;i<=q;++i)
	{
        string s=inf.readToken("[01?]{"+to_string(n)+"}");
        inf.readEoln();
        ensuref(s.length()==n,"OPPS");
		for (int j=1;j<=n;++j) B[i][j]=(s[j-1]!='?');
    }
	for (int i=1;i<=q;++i)
		for (int j=i+1;j<=q;++j)
			ensuref((B[i]&B[j])==B[i]||(B[i]&B[j])==B[j]||!(B[i]&B[j]).any(),"OPPS");
	inf.readEof();
    return 0;
}
