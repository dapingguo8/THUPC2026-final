#include<bits/stdc++.h>
#define cmin(a,b) (a>(b)?a=(b),1:0)
#define cmax(a,b) (a<(b)?a=(b),1:0)
#define dmin(a,b) ((a)<(b)?(a):(b))
#define dmax(a,b) ((a)>(b)?(a):(b))
namespace io{
	int F(){
		int n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
	int G(){
		int n=0,F=0;
		char ch;
		while((ch=getchar())!='-'&&(ch<'0'||ch>'9'));
		ch=='-'?F=1:n=ch-'0';
		while((ch=getchar())>='0'&&ch<='9')n=n*10+ch-'0';
		return F?-n:n;
	}
}
int k;
struct it{
	int x[2],y[2],z[2]; //y:1=opposite 3=min 4=assign 5=addoppo 
}q[4444444];
int hq,tq;
int F(int n1, int n2=0){
	hq=0,tq=1;
	q[hq]=(it){{n1,n2},{},{}};
	while(hq!=tq){
		it &h = q[hq];
		int m=h.x[0];
		int r=(m+k)%(2*k);
		int x=(m+k)/(2*k);
		if(m+1<3*k){
			h.y[0]=4;
			h.z[0]=m-k+1;
			if(h.x[1]){
				h.y[1]=4;
				h.z[1]=m-k+2;
			}
		}
		else {
			if(r==0){
				h.y[0]=4;
				h.z[0]=1;
				if(h.x[1]){
					q[tq++]=(it){{m+1-x,m+2-x},{},{}};
					h.y[1]=3;
				}
			}
			else if(r==1){
				q[tq++]=(it){{m-x,m-x+1},{},{}};
				h.y[0]=3;
				if(h.x[1]){
					h.y[1]=1;
				}
			}
			else if((m-x)%(k+k)==k-1){
				q[tq++]=(it){{m-x-1,m-x},{},{}};
				h.y[0]=3;
				if(h.x[1]){
					h.y[1]=4;
					h.z[1]=2;
				}
			}
			if(h.x[1]){
				if(r==k+k-1){
					h.y[1]=4;
					h.z[1]=1;
					if(h.y[0]==0){
						h.y[0]=1;
						q[tq++]=(it){{m-x,0},{},{}};
					}
				}
				else if(r!=0&&(m+1-x)%(k+k)==k-1){
					if(r!=1){
						q[tq++]=(it){{m-x,m+1-x},{},{}};
					}
					h.y[1]=3;
					if(!h.y[0]){
						h.y[0]=1;
					}
				}
			}
			if(h.y[0]==0&&h.y[1]==0){
				if(r>=x){
					h.y[0]=5;
					h.z[0]=r/x;
					q[tq++]=(it){{m-r/x*x,h.x[1]},{},{}};
					if(h.x[1]){
						h.y[1]=5;
						h.z[1]=h.z[0];
					}
				}
				else{
					h.y[0]=1;
					q[tq++]=(it){{m-x,h.x[1]},{},{}};
					if(h.x[1]){
						h.y[1]=1;
					}
				}
			}
		}
		assert(tq<=hq+2);
		++hq;
	}
	for(int i=tq-2;i>=0;--i){
		for(int j=0;j<=1;++j){
			if(q[i].x[j]){
				switch(q[i].y[j]){
					case 1: q[i].z[j]=q[i+1].z[j]+1;break;
					case 3: q[i].z[j]=dmin(q[i+1].z[0],q[i+1].z[1])+1;break;
					case 5: q[i].z[j]+=q[i+1].z[j];break;
				}
			}
		}
	}
	if(n2){
		return dmin(q[0].z[0],q[0].z[1]);
	}
	return q[0].z[0];
}
int main(){
	int T=io::F();
	while(T--){
		int n=io::G();
		k=io::G();
		int s=io::G();
		
		if(n<=k){
			puts("1");
			continue;
		}
		if((s-1)%(2*k)>=k){
			puts("0");
			continue;
		}
		int x=(s-1)/(2*k);
		if(x==0){
			printf("%lld\n",F(n));
		}
		else{
			int r=(n-x)%(k*2);
			if(r==k-1){
				printf("%lld\n",F(n-x-1,n-x));
			}
			else{
				printf("%lld\n",F(n-x));
			}
		}
	}
	return 0;
}