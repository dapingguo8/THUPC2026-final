#include<bits/stdc++.h>
using namespace std;
char *p1,*p2,buf[100000];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
int read()
{
    int x=0,f=1;
    // cin>>x;return x;
    char ch=nc();
    while(ch<48||ch>57)
    {
        if(ch=='-')
            f=-1;
        ch=nc();
    }
    while(ch>=48&&ch<=57)
        x=x*10+ch-48,ch=nc();
   	return x*f;
}
namespace WTrie {
    #define clz(x) __builtin_clzll(x)
    #define ctz(x) __builtin_ctzll(x)
    #define e 1ull
    typedef unsigned long long ull;
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
    const int g=6,mask=63,w=64;
    int d; ull buff[1<<25],*bf=buff,*a[6];
    ull *nowa(int sz) {bf+=sz; return bf-sz;}

    void build(int V) {
        for(d=0;;d++) {
            int c=(V+(e<<(d+1)*g)-1)>>(d+1)*g; a[d]=nowa(c);
            if(c==1) return;
        }
    }
    void ins(int x) {
        rep(i,0,d) {
            int p=x>>i*g&mask, s=x>>(i+1)*g;
            if(a[i][s]&(e<<p)) return; a[i][s]|=(e<<p);
        }
    }
    void del(int x) {
        rep(i,0,d) {
            int p=x>>i*g&mask, s=x>>(i+1)*g;
            a[i][s]&=~(e<<p); if(a[i][s]) return;
        }
    }
    int pre(int x) {
        rep(i,0,d) {
            int p=x>>i*g&mask, s=x>>(i+1)*g; ull v=a[i][s], u=v&((e<<p)-1);
            if(u) {
                int res=(x>>(i+1)*g<<(i+1)*g)+((mask-clz(u))<<i*g);
                per(j,i-1,0) res+=(mask-clz(a[j][res>>(j+1)*g]))<<j*g;
                return res;
            }
        } return -1;
    }
    int suc(int x) {
        rep(i,0,d) {
            int p=x>>i*g&mask, s=x>>(i+1)*g; ull v=a[i][s], u=(v>>p)>>1; //不能用p+1
            if((v>>p)>>1) {
                int res=(x>>(i+1)*g<<(i+1)*g)+((ctz(u)+p+1)<<i*g);
                per(j,i-1,0) res+=ctz(a[j][res>>(j+1)*g])<<j*g;
                return res;
            }
        } return -1;
    }
}
vector<int>Z;
int n,K;
int main()
{
    n=read();K=read();
    WTrie::build(1<<27);
    for(int i=1,w;i<=n;++i)
    {
        // cerr<<"#"<<i<<endl;
        w=read();Z.push_back(w);
        int k=WTrie::pre(w);
        int flag=0;
        // cerr<<"AT : "<<w;
        // cerr<<"PRE: "<<k<<endl;
        if(k!=-1)
        {
            if((w^k)<K)flag=1;
            // cerr<<w<<"::"<<*k<<" "<<(w^*k)<<endl;
        }
        if(!flag){
            k=WTrie::suc(w);
            // cerr<<"SUF: "<<k<<endl;
            if(k!=-1)
            {
                // cerr<<w<<":"<<*k<<" "<<(w^*k)<<endl;
                if((w^k)<K)flag=1;
            }
        }
        putchar(flag?'Y':'N');
        // if(flag)cerr<<i<<",";
        WTrie::ins(w);
        // cerr<<"INS: "<<w<<endl;
        if(flag)
        {
            // cerr<<"DELETE\n";
            for(auto k:Z)WTrie::del(k);
            Z.clear();
        }
    }
    putchar('\n');
    cerr<<clock()<<" FOR BF\n";
}