#include<bits/stdc++.h>
using namespace std;
char *p1,*p2,buf[100000];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
int read()
{
    int x=0,f=1;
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

set<int>S;
int n,K;
int main()
{
    n=read();K=read();
    for(int i=1,w;i<=n;++i)
    {
        // cerr<<"#"<<i<<endl;
        w=read();
        auto k=S.lower_bound(w);
        int flag=0;
        if(k!=S.end())
        {
            if((w^*k)<K)flag=1;
            // cerr<<w<<"::"<<*k<<" "<<(w^*k)<<endl;
        }
        if(k!=S.begin())
        {
            --k;
            // cerr<<w<<":"<<*k<<" "<<(w^*k)<<endl;
            if((w^*k)<K)flag=1;
        }
        putchar(flag?'Y':'N');
        // if(flag)cerr<<i<<",";
        S.insert(w);
        if(flag)S.clear();
    }
    putchar('\n');
    cerr<<clock()<<" FOR BF\n";
}