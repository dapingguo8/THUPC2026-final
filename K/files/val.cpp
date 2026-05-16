#include "testlib.h"
 
using namespace std;
int f[200005];
int find(int u){
	return f[u]==u?u:f[u]=find(f[u]);
}
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int t=inf.readInt(1, 1'0000, "t");
    inf.readSpace();
    inf.readInt(1, 1, "q");
    inf.readEoln();
    int sn=0;
    for(int i=1;i<=t;i++){
        setTestCase(i);
    	int n=inf.readInt(3, 30, "n");
    	sn+=n;
    	inf.readSpace();
    	int s=inf.readInt(1, 1<<(n - 1), "s");
    	inf.readEoln();
    	for(int j=1;j<=n;j++)f[j]=j;
    	for(int j=1;j<n;j++){
    		int x,y;
    		x = inf.readInt(1, n - 1, "u");
    		inf.readSpace();
    		y = inf.readInt(x + 1, n, "v");
    		inf.readEoln();
    		ensuref(find(x)!=find(y), "Graph is not a tree.");
    		f[find(x)]=find(y);
    	}
    }
    inf.readEof();
}
