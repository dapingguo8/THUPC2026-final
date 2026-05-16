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

int a[50000000][2];
int n,K;
vector<int>Z;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    n=read();K=read();
    int z=0,X=0;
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