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
int main(int argc,char** argv){
	registerGen(argc,argv,1);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=opt<int>("t");
	int n=opt<int>("n");
	vector<int>p = rnd.partition(t, n-2*t);
	cout<<t<<' '<<1<<endl;
	for(int i=1;i<=t;i++){
		p[i-1] += 2;
		cout<<p[i-1]<<' '<<rnd.next(1, p[i-1] + 1)<<endl;
		vector<int>w;
		for(int j=0;j<p[i-1];j++){
			w.push_back(j+1);
		}
		shuffle(w.begin(), w.end());
		vector<pair<int,int>>e;
		for(int j=1;j<w.size();j++){
			e.push_back({w[j-1], w[j]});
		}
		shuffle(e.begin(), e.end());
		for(auto it:e){
		    if(it.first>it.second)swap(it.first,it.second);
			cout<<it.first<<" "<<it.second<<"\n";
		}
	}
}