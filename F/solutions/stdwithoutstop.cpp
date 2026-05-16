#include<bits/stdc++.h>
using namespace std;
const int maxn=200005,thre=7,maxs=(1<<(thre-2))+5;
int T,n;
int a[maxn];
long long sum[maxn];
long long f[2][thre][maxn][maxs];
bool g[2][thre][maxn][maxs];
long long dfs(int dir,int fr,int bk,int S){
    int hav=0;
    if(fr<n)
        hav=1;
    for(int i=bk+1;i<=n&&i<=bk+4;i++)
        if(((S>>(i-bk-1))&1)==0&&i!=fr)
            hav=1;
    if(hav==0)
        return 0;
    if(fr-bk>=thre&&dir==0){
        long long res=sum[n]-sum[fr];
        for(int i=bk+1;i<=fr-1;i++)
            if(((S>>(i-bk-1))&1)==0)
                res-=a[i];
        return res;
    }
    if(fr-bk<thre&&g[dir][fr-bk-1][bk][S])
        return f[dir][fr-bk-1][bk][S];
    long long res=-1e18;
    if(dir==0){
        int flg=0;
        for(int i=fr+1;i<=n&&i<=fr+4;i++)
            flg=1,res=max(res,a[i]-dfs(1,i,bk,S|(1<<(fr-bk-1))));
        // if(flg==0)
            // res=-dfs(1,fr,bk,S);
    }
    else{
        int flg=0;
        for(int i=bk+1;i<=n&&i<=bk+4;i++)
            if(((S>>(i-bk-1))&1)==0&&i!=fr){
                flg=1;
                if(i<fr)
                    res=max(res,a[i]-dfs(0,fr,i,S>>(i-bk)));
                if(i>fr)
                    res=max(res,a[i]-dfs(1,i,fr,0));
            }
        // if(flg==0)
            // res=-dfs(0,fr,bk,S);
    }
    if(fr-bk<thre)
        f[dir][fr-bk-1][bk][S]=res,g[dir][fr-bk-1][bk][S]=1;
    return res;
}
int main(){
    memset(g,0,sizeof(g));
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=3;i<=n;i++)
            scanf("%d",&a[i]),sum[i]=sum[i-1]+a[i];
        for(int i=n;i>=1;i--)
            for(int j=i-1;j>=1&&j>=i-5;j--)
                for(int k=0;k<=1;k++)
                    for(int s=0;s<(1<<(i-j-1));s++)
                        dfs(k,i,j,s);
        printf("%lld\n",dfs(1,2,1,0));
        for(int i=0;i<=1;i++)
            for(int j=0;j<=thre-1;j++)
                for(int k=0;k<=n;k++)
                    for(int s=0;s<maxs;s++)
                        g[i][j][k][s]=0;
    }
    return 0;
}