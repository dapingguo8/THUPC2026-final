#include<bits/stdc++.h>
using namespace std;
mt19937_64 rnd(23434);
unsigned long long rev(int x)
{
    return x^((x&1)<<18);
}
unsigned long long reg(int x)
{
    return x^((x&1)<<8);
}
void g1(int n,int V,int k,string w)
{
cerr<<"GENERATE: "<<w<<endl;
    FILE*ou=stdout;
    n-=rand()%10;
    // int n=5e6,V=1e8,k=rand()%10+2;
    cerr<<k<<endl;
    fprintf(ou,"%d %d\n",n,k);
    for(int i=1;i<=n;++i)fprintf(ou,"%d%c",(rev(i)*(3*k)+3)%V+1," \n"[i==n]);
    // putchar('\n');
    // fclose(ou);
    cerr<<"RUN\n";
    // system("bf <w.in >w.out");
    // system(("std <"+w+".in >"+w+".out").c_str());
}
void g2(int n,int V,int k,string w)
{
cerr<<"GENERATE: "<<w<<endl;

    FILE*ou=stdout;
    n-=rand()%10;
    // int n=5e6,V=1e8,k=rand()%10+2;
    cerr<<k<<endl;
    mt19937_64 rnd(n+V+k+rand());
    fprintf(ou,"%d %d\n",n,k);
    for(int i=1;i<=n;++i)fprintf(ou,"%d%c",(rnd())%V+1, " \n"[i==n]);
    // fclose(ou);
    cerr<<"RUN\n";
    // system("bf <w.in >w.out");
    // system(("std <"+w+".in >"+w+".out").c_str());
}
void g3(int n,int V,int k,string w)
{
assert(k==2||k==4||k==8);
cerr<<"GENERATE: "<<w<<endl;
    FILE*ou=stdout;
    n-=rand()%10;
    // int n=5e6,V=1e8,k=rand()%10+2;
    cerr<<k<<endl;
    fprintf(ou,"%d %d\n",n,k);
    for(int i=1;i<=n;++i)fprintf(ou,"%d%c",(reg(i)*k)%V+1, " \n"[i==n]);
    // fclose(ou);
    // putchar('\n');
    cerr<<"RUN\n";
    // system("bf <w.in >w.out");
    // system(("std <"+w+".in >"+w+".out").c_str());
}
void g4(int n,int V,int k,string w)
{
cerr<<"GENERATE: "<<w<<endl;
    assert(k>=64&&k<128);
    FILE*ou=stdout;
    n-=rand()%10;
    // int n=5e6,V=1e8,k=rand()%10+2;
    cerr<<k<<endl;
    fprintf(ou,"%d %d\n",n,k);
    for(int i=1;i<=n;++i)fprintf(ou,"%d%c",(reg(i)*128)%V+1, " \n"[i==n]);
    // putchar('\n');
    // fclose(ou);
    cerr<<"RUN\n";
    // system("bf <w.in >w.out");
    // system(("std <"+w+".in >"+w+".out").c_str());
}
int main(int argc,char*argv[])
{
    assert(argc==5);
    int n,V,k,id;
    sscanf(argv[1],"%d",&n);
    sscanf(argv[2],"%d",&V);
    sscanf(argv[3],"%d",&k);
    sscanf(argv[4],"%d",&id);
    srand(n^k^V^id+213);
    cerr<<n<<" "<<V<<" "<<k<<" "<<id<<endl;
    if(id==1)g1(n,V,k,"any");
    else if(id==2)g2(n,V,k,"any");
    else if(id==3)g3(n,V,k,"any");
    else if(id==4)g4(n,V,k,"any");

    // if(system("fc w.out w1.out"))return cerr<<"!!!",0;
    // return main();
}
