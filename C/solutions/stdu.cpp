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

int a[100000000/64+1][2];
pair<unsigned long long,int> b[100000000/64+1];
int n,K;
int sta[5000010],top;
vector<int>Z;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    n=read();K=read();
    int z=0,X=0;
    if(K<=64)
    {
        unsigned long long ZZ[64]={};
        for(int i=0;i<64;++i)
            for(int j=0;j<64;++j)
                if((i^j)<K)ZZ[i]|=1ull<<j;
        unsigned long long O=0;
        int TT=0;
        for(int i=1,w;i<=n;++i)
        {
            w=read();
            int c=w&63;w>>=6;//O+=w+ZZ[c]+b[w];
            auto&A=b[w];
            if(A.second!=TT)A={0ull,TT};
            // cerr<<A<<" : "<<c<<" "<<(ZZ[c]&15)<<endl;
            if(ZZ[c]&A.first)
            {
                putchar('Y');
                // b.clear();
                // cerr<<"SIZE: "<<i-TT<<endl;
                TT=i;
                // while(top)b[sta[top--]]=0;
            }
            else A.first|=1ull<<c,putchar('N');
        }
        putchar('\n');
        cerr<<clock()<<"FORSTDSPE"<<O<<endl;
        return 0;
    }
    while((1<<z)<=K)z++;--z;
    cerr<<z<<endl;
    for(int i=1,w;i<=n;++i)
    {
        w=read();Z.push_back(w);
        int o=w>>z;
        int &A=a[o>>1][o&1],&B=a[o>>1][!(o&1)];
        // cerr<<w<<" "<<A<<" "<<B<<" "<<o<<endl;
        int flag=0;
        if(A)flag=1;
        else if(B){if((B^w)<K)flag=1;}
        A=w;
        if(flag)
        {
            putchar('Y');++X;
            // cerr<<i<<",";
            for(int i:Z)a[i>>z+1][i>>z&1]=0;
            Z.clear();
        }
        else putchar('N');
    }
    putchar('\n');
    cerr<<clock()<<" FOR STD "<<X<<"\n";
}