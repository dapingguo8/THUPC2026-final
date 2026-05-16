#include<bits/stdc++.h>
using namespace std;
const int maxn=20,maxs=(1<<16)+5;
int T,n;
int a[maxn];
long long f[2][maxn][maxn][maxs],rec[2][maxn][maxn][maxs];
long long dfs(int dir,int Shiro,int White,int S){
    //dir = 0 / 1 means that the current player is Shiro / White
    int hav=0;
    for(int i=Shiro+1;i<=n&&i<=Shiro+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    for(int i=White+1;i<=n&&i<=White+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    if(hav==0)
        return 0;
    if(rec[dir][Shiro][White][S]!=0)
        return f[dir][Shiro][White][S];
    long long res=-1e18;
    if(dir==0){
        int flg=0;
        for(int i=Shiro+1;i<=n&&i<=Shiro+4;i++)
            if(((S>>(i-1))&1)==0){
                flg=1;
                long long val=a[i]-dfs(1,i,White,S^(1<<(i-1)));
                if(val>=res)
                    res=val,rec[dir][Shiro][White][S]=i;
            }
        if(flg==0)
            res=-dfs(1,Shiro,White,S),rec[dir][Shiro][White][S]=-1;
    }
    else{
        int flg=0;
        for(int i=White+1;i<=n&&i<=White+4;i++)
            if(((S>>(i-1))&1)==0){
                flg=1;
                long long val=a[i]-dfs(0,Shiro,i,S^(1<<(i-1)));
                if(val>=res)
                    res=val,rec[dir][Shiro][White][S]=i;
            }
        if(flg==0)
            res=-dfs(0,Shiro,White,S),rec[dir][Shiro][White][S]=-1;
    }
    return f[dir][Shiro][White][S]=res;
}
void out(int dir,int Shiro,int White,int S){
    int hav=0;
    for(int i=Shiro+1;i<=n&&i<=Shiro+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    for(int i=White+1;i<=n&&i<=White+4;i++)
        if(((S>>(i-1))&1)==0)
            hav=1;
    if(hav==0)
        return ;
    if((S>>(n-1))&1)
        return;
    int nxt=rec[dir][Shiro][White][S];
    if(nxt==-1)
        return;
    cout<<nxt<<" ";
    if(dir==0)
        out(dir^1,nxt,White,S^(1<<(nxt-1)));
    else out(dir^1,Shiro,nxt,S^(1<<(nxt-1)));
}
int main(){
    memset(rec,0,sizeof(rec));
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=3;i<=n;i++)
            scanf("%d",&a[i]);
        printf("%lld\n",dfs(0,1,2,3));
        // out(0,1,2,3);
        // puts("");
        for(int i=0;i<=1;i++)
            for(int j=0;j<=n;j++)
                for(int k=0;k<=n;k++)
                    for(int s=0;s<(1<<n);s++)
                        rec[i][j][k][s]=0;
    }
    return 0;
}