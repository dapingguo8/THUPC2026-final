#include"testlib.h"
using namespace std;
int main(signed argc, char *argv[]){
	registerInteraction(argc,argv);
	int t=inf.readInt();
	int tp=inf.readInt();
	cout<<t<<' '<<tp<<endl;
	if(tp==1){
		tout<<t<<' '<<2<<endl;
		for(int i=1;i<=t;i++){
		    setTestCase(i);
			int n=inf.readInt();
			int s=inf.readInt();
			cout<<n<<' '<<s<<endl;
			tout<<n<<" "<<s<<endl;
			
			for(int j=1;j<n;j++){
				int x=inf.readInt();
				int y=inf.readInt();
				cout<<x<<' '<<y<<endl;
				int a=ouf.readInt();
				int b=ouf.readInt();
				tout<<a<<' '<<b<<endl;
				if(!((a==x and b==y) or (a==y and b==x))){
				    cout << -1 << ' ' << -1 << endl;
					quitf(_wa,"Invalid direction of edge: must be %d->%d or %d->%d, but %d->%d found.", x, y, y, x, a, b);
				}
			}
		}
	}
	else{
		
		vector<pair<vector<pair<int,int>>, pair<int,int>>>p;
		p.resize(t + 1);
		for(int i=1;i<=t;i++){
			int n=inf.readInt();
			int s=inf.readInt();
			for(int j=1;j<n;j++){
				int a=inf.readInt();
				int b=inf.readInt();
				p[i].first.push_back({a,b});
			}
			p[i].second={s,i};
		}
		shuffle(p.begin()+1,p.begin()+t+1);
		for(int i=1;i<=t;i++){
		    setTestCase(p[i].second.second);
			cout<<p[i].first.size()+1<<endl;
			shuffle(p[i].first.begin(),p[i].first.end());
			for(auto it:p[i].first){
				cout<<it.first<<' '<<it.second<<endl;
			}
			int s=ouf.readInt();
			if(s!=p[i].second.first){
			    cout << -1 << ' ' << -1 << endl;
				quitf(_wa,"Recovery failed: for true s = %d reported s = %d.", p[i].second.first, s);
			}
			tout << s << endl;
		}
	}
	quitf(_ok,"Congratulations!");
}