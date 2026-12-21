#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll const maxn=2e5;
ll T,n;
map<ll,vector<ll>>mp;
void sol(){
	mp.clear();
	cin>>n;
	for(ll i=1;i<=n;i++){
		ll x;
		cin>>x;
		mp[x].push_back(i);
	}
	vector<vector<ll>>ans;
	while(1){
		auto [h,p]=*mp.begin();
		sort(p.begin(),p.end());
		if(p.size()==1){
			if(mp.size()==1){
				cout<<"Yes\n";
				for(auto g:ans){
					for(auto h:g){
						cout<<h<<" ";
					}
					cout<<"\n";
				}
				return;
			}
			cout<<"No\n";
			return;
		}
		if(p.size()&1){
			ans.push_back({3});
			ans.back().push_back(p.back());
			p.pop_back();
			ans.back().push_back(p.back());
			p.pop_back();
			mp[h*3].push_back(p.back());
			ans.back().push_back(p.back());
			p.pop_back();
		}
		while(p.size()){
			ans.push_back({2});
			ans.back().push_back(p.back());
			p.pop_back();
			mp[h*2].push_back(p.back());
			ans.back().push_back(p.back());
			p.pop_back();
		}
		mp.erase(mp.begin());
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		sol();
	}
	
	
	return 0;
}