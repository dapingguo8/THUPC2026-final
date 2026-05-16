#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t,tp;
	cin>>t>>tp;
	int tm=clock();
	while(t--){
		if(tp==1){
			int n,s;
			cin>>n>>s;
			for(int i=1;i<n;i++){
				int a,b;
				cin>>a>>b;
				if(a==s or b==s){
					cout<<b<<' '<<a<<endl;
				}
				else cout<<a<<' '<<b<<endl;
			}
		}
		else{
			int n;
			cin>>n;
			map<int,int>mp,mp2;
			
			for(int i=1;i<n;i++){
				int a,b;
				cin>>a>>b;
				mp[a]++;
				mp[b]++;
				if(a>b){
					mp2[a]++;
					mp2[b]++;
				}
			}
			if(mp2.empty()){
				cout<<n+1<<endl;
			}
			else if(mp2.size()==2){
				for(auto it:mp2){
					if(mp[it.first]==1){
						cout<<it.first<<endl;
					}
				}
			}
			else{
				for(auto it:mp2){
					if(it.second>1){
						cout<<it.first<<endl;
					}
				}
			}
		}
	}
	int q=0;
	while(clock()-t<1200)q++;
	cerr<<q<<endl;
}