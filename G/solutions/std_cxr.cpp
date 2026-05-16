#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read(){
    int x=0,w=1;
    char ch=0;
    while (ch<'0' || ch>'9'){
        ch=getchar();
        if (ch=='-') w=-1;
    }
    while (ch<='9' && ch>='0'){
        x=(x<<1)+(x<<3)+ch-'0';
        ch=getchar();
    }
    return x*w;
}
const int N=1<<23;
int tim,k;
int f[N];
char vis[N];
unordered_map<int, int>g;
int F(int n){
    //printf("[%d]\n",n);
    if (n<=k) return 1;
    if (n<3*k) return n-k+1;
    if (n%(k<<1)==k) return 1;
    int x=(n+k)/(k<<1);
    if (n<N && vis[n]==tim) return f[n];
    if (n>=N && g[n]) return g[n];
    int res;
    if (n%(k<<1)==k+1)
        res=min(F(n-x),F(n-x+1))+1;
    else if ((n-x)%(k<<1)==k-1)
        res=min(F(n-x),F(n-x-1))+1;
    else{
        int tmp=(n+k)-((k*x)<<1);
        if (tmp>=x) {
            int cnt=tmp/x;
            res=F(n-cnt*x)+cnt;
        }else res=F(n-x)+1;
    }
    if (n<N) vis[n]=tim,f[n]=res;
    else g[n]=res;
    return res;
}
int main(){
    int T=read();
    while (T--){
        int n=read();
        k=read();
        int s=read();
        g.clear();
        ++tim;
        if ((s-1)%(k<<1)>=k){
            puts("0");
            continue;
        }
        int x=(s-1)/(k<<1);
        if (x){
            if ((n-x)%(k<<1)==k-1)
                printf("%d\n",min(F(n-x-1),F(n-x)));
            else printf("%d\n",F(n-x));
        }else printf("%d\n",F(n));
    }
    return 0;
}