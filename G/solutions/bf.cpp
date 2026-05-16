#include<bits/stdc++.h>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
namespace io{
	int F(){
		int n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
	long long G(){
		long long n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
}
int f[1111][1111],d[1111][1111];
int g[1111][1111],h[1111][1111];
int tmpf[1111],tmpg[1111];
int main(){
    int T=io::F();
    while(T--){
        long long n=io::G();
        long long k=io::G();
        long long s=io::G();
        memset(f[k],-1,sizeof(f[k]));
        memset(g[k],63,sizeof(g[k]));
        for(int i=1;i<=k;++i){
            f[k][i]=1;
            g[k][i]=0;
        }
        for(int i=k+1;i<=n;++i){
            memset(f[i],-1,sizeof(f[i]));
            memset(g[i],63,sizeof(g[i]));
            while(1){
                bool ok=1;
                memset(tmpf,-1,sizeof(int)*(i+1));
                memset(tmpg,63,sizeof(int)*(i+1));
                for(int j=1;j<=(i+k-1)/k;++j){
                    if(j==1){
                        cmax(tmpf[j],1);
                        cmin(tmpg[j],0);
                        int l1=i/k;
                        int l2=(i+k-1)/k;
                        int l3=(i-1+k-1)/k;
                        if(cmax(tmpf[j],1+g[i][l1]))d[i][j]=0;
                        if(cmax(tmpf[j],1+g[i][l2]))d[i][j]=0;
                        if(k>1)if(cmax(tmpf[j],1+g[i-1][l1]))d[i][j]=1;
                        if(k>1)if(cmax(tmpf[j],1+g[i-1][l3]))d[i][j]=1;
                    }
                    else{
                        if(cmax(tmpf[j],g[i][j-1]))d[i][j]=0;
                        if(cmax(tmpf[j],g[i-1][j-1]))d[i][j]=1;
                        if(cmin(tmpg[j],f[i][j-1]))h[i][j]=0;
                        if(cmin(tmpg[j],f[i-1][j-1]))h[i][j]=1;
                    }
                }
                for(int j=1;j<=(i+k-1)/k;++j){
                    if(tmpf[j]!=f[i][j])ok=0;
                    if(tmpg[j]!=g[i][j])ok=0;
                }
                if(ok)break;
                memcpy(f[i],tmpf,sizeof(int)*(i+1));
                memcpy(g[i],tmpg,sizeof(int)*(i+1));
            }
        }
        printf("%d\n",f[n][(s-1)/k+1]);
    }
	return 0;
}