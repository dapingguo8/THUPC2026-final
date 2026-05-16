#include "testlib.h"
#include<bits/stdc++.h>
using namespace std;
int T,n,V;

int main(int argc,char* argv[]){

    registerGen(argc, argv, 1);
    int cs=atoi(argv[1]);
    int rd=atoi(argv[2]);

    int T,tag=0;
    if(cs<=7)
        T=1000;
    else if(cs<=9)
        T=100;
    else if(cs<=10)
        T=2;
    else if(cs<=12)
        T=1;
    else if(cs==13)
        T=50;
    else if(cs==14)
        T=2;
    printf("%d\n",T);
    int sum=0;
    while(T--){
        // n=rnd()%8+4;
        if(cs==1)
            n=6;
        if(cs==2)
            n=7;
        if(cs==3)
            n=8;
        if(cs==4)
            n=10;
        if(cs==5)
            n=12;
        if(cs==6)
            n=15;
        if(cs==7)
            n=20;
        if(cs==8)
            n=100;
        if(cs==9)
            n=1000;
        if(cs==10)
            n=50000;
        if(cs==11||cs==12)
            n=100000;
        if(cs==13)
            n=rnd.next(2500)+6;
        if(cs==14)
            n=50000,tag++;
        sum+=n;
        // n=rnd()%7+7;
        printf("%d\n",n);
        if(cs==14){
            for(int i=3;i<=n;i++){
                int v;
                if(i%4==tag)
                    v=1000000000;
                else v=1;
                printf("%d",v);
                if(i!=n)
                    printf(" ");
                else printf("\n");
            }
            continue;
        }
        if(rnd.next(3))
            V=rnd.next(5)+5;
        else if(rnd.next(3))
            V=rnd.next(90)+10;
        else if(rnd.next(3))
            V=rnd.next(900)+100;
        else V=1000000000;
        for(int i=3;i<=n;i++){
            int v=rnd.next(V)+1;
            printf("%d",v);
            if(i!=n)
                printf(" ");
            else printf("\n");
        }
    }
    ensure(sum<=100000);
    return 0;
}