#include"testlib.h"
using namespace std;
vector<pair<int,int>>prufer(vector<int>p){
	set<int>st;
	int n=p.size()+2;
	map<int,int>mp;
	for(auto it:p){
		mp[it]++;
	}
	for(int i=1;i<=n;i++){
		if(!mp[i])st.insert(i);
	}
	vector<pair<int,int>>res;
	for(auto it:p){
		auto mn=*(st.begin());
		st.erase(mn);
		res.push_back({mn,it});
		mp[it]--;
		if(mp[it]==0){
			st.insert(it);
		}
	}
	auto x=*(st.begin());
	st.erase(st.begin());
	auto y=*(st.begin());
	res.push_back({x,y});
	return res;
}
int a[10];
int t;
vector<vector<pair<int,int>>>res;
void dfs(int u,int n){
	if(u==n-1){
	    if(res.size() >= 10000){
	        if(t==1)return;
	        else res.resize(0);
	    }
		vector<int>tmp;
		for(int i=1;i<=u-1;i++)tmp.push_back(a[i]);
		vector<pair<int,int>>data=prufer(tmp);
		if(n>=6){
			data.push_back({rnd.next(1,1<<(n-1)),0});
			res.push_back(data);
		}
		else {
			data.push_back({0,0});
			for(int i=1;i<=1<<(n-1);i++){
				data[n-1].first=i;
				res.push_back(data);
			}
		}
		
		return;
	}
	for(int i=1;i<=n;i++){
		a[u]=i;
		dfs(u+1,n);
	}
}
int main(int argc,char** argv){
	registerGen(argc,argv,1);
	ios::sync_with_stdio(0);
	cin.tie(0);
	t=opt<int>("t");
	int n=opt<int>("n");
	if(n<=5){
		for(int i=3;i<=n;i++){
			dfs(1,i);
		}
	}
	else if(n<=7){
		dfs(1,n);
	}
	else{
		for(int i=1;i<=min(10000, t);i++){
			vector<int>tmp;
			for(int j=1;j<=n-2;j++){
				tmp.push_back(rnd.next(1,n));
			}
			auto tr=prufer(tmp);
			tr.push_back({rnd.next(1,1<<(n-1)),0});
			res.push_back(tr);
		}
	}
	shuffle(res.begin(),res.end());
	cout<<res.size()<<' '<<1<<endl;
	for(auto it:res){
		int n=it.size();
		cout<<n<<' '<<it[n-1].first<<endl;
		shuffle(it.begin(),it.end());
		for(int i=0;i<n;i++){
			if(it[i].second){
			    if(it[i].first>it[i].second)swap(it[i].first,it[i].second);
			    cout<<it[i].first<<' '<<it[i].second<<endl;
			}
		}
	}
}