#include<bits/stdc++.h>
using namespace std;
const int maxn=20,maxs=(1<<16)+5;
int T,n;
int a[maxn];
long long sum[maxn];
long long f[2][maxn][maxn][maxs];
bool g[2][maxn][maxn][maxs];
long long dfs(int dir,int fr,int bk,int S){
    //dir = 0 / 1 means that the current player is the player in the front / back
    int hav=0;
    for(int i=fr+1;i<=n&&i<=fr+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    for(int i=bk+1;i<=n&&i<=bk+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    if(hav==0)
        return 0;
    if(fr-bk>=6&&dir==0){
        long long res=sum[n]-sum[fr];
        for(int i=bk+1;i<=fr-1;i++)
            if(((S>>(i-1))&1)==0)
                res-=a[i];
        return res;
    }
    if(fr-bk<6&&g[dir][fr][bk][S])
        return f[dir][fr][bk][S];
    long long res=-1e18;
    if(dir==0){
        int flg=0;
        for(int i=fr+1;i<=n&&i<=fr+4;i++){
            if(((S>>(i-1))&1)==0){
                flg=1;
                long long val=a[i]-dfs(1,i,bk,S^(1<<(i-1)));
                if(val>=res)
                    res=val;
            }
            else assert(0);
        }
        if(flg==0)
            res=-dfs(1,fr,bk,S);
    }
    else{
        int flg=0;
        for(int i=bk+1;i<=n&&i<=bk+4;i++)
            if(((S>>(i-1))&1)==0){
                flg=1;
                if(i<fr){
                    long long val=a[i]-dfs(0,fr,i,S^(1<<(i-1)));
                    if(val>=res)
                        res=val;
                }
                else if(i>fr){
                    long long val=a[i]-dfs(1,i,fr,S^(1<<(i-1)));
                    if(val>=res)
                        res=val;
                }
                else assert(0);
            }
        if(flg==0)
            res=-dfs(0,fr,bk,S);
    }
    if(fr-bk<6)
        f[dir][fr][bk][S]=res,g[dir][fr][bk][S]=1;
    return res;
}
int main(){
    memset(g,0,sizeof(g));
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=3;i<=n;i++)
            scanf("%d",&a[i]),sum[i]=sum[i-1]+a[i];
        printf("%lld\n",dfs(1,2,1,3));
        for(int i=0;i<=1;i++)
            for(int j=0;j<=n;j++)
                for(int k=0;k<=n;k++)
                    for(int s=0;s<(1<<n);s++)
                        g[i][j][k][s]=0;
    }
    return 0;
}