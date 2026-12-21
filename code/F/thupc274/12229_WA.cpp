#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
typedef __int128 lll;
typedef long double ld;
const int maxn=1e9+7;
ll T,n,a[222222];
void SOLVE(){
	std::map<ll,std::set<ll>> mp;
	std::cin>>n;
	for(int i=1;i<=n;i++){
		std::cin>>a[i];
		mp[a[i]].insert(i);
	}
	std::vector<pair<ll,std::vector<ll>>> out;
	bool ok=1;
	while(1){
		if((int)mp.size()==1&&mp.begin()->second.size()==1){
			break;
		}
		ll w=mp.begin()->first;
		std::set<ll> &st=mp.begin()->second;
		ll c=(int)st.size();
		if(c==1){
			ok=0;
			break;
		}
//		std::cout<<w<<' '<<c<<"\n";
		if((c%2==0&&c%3!=0)||(c%6==0&&mp.find(3*w)==mp.end()&&mp.find(2*w)!=mp.end())){
			while(!st.empty()){
				ll x=*st.begin(); st.erase(st.begin());
				ll y=*st.begin(); st.erase(st.begin());
				out.push_back({2,{x,y}});
				mp[2*w].insert(x);
			}
			mp.erase(mp.begin());
		}else if(c%3==0){
			while(!st.empty()){
				ll x=*st.begin(); st.erase(st.begin());
				ll y=*st.begin(); st.erase(st.begin());
				ll z=*st.begin(); st.erase(st.begin());
				out.push_back({3,{x,y,z}});
				mp[3*w].insert(x);
			}
			mp.erase(mp.begin());
		}else{
			ll x=*st.begin(); st.erase(st.begin());
			ll y=*st.begin(); st.erase(st.begin());
			ll z=*st.begin(); st.erase(st.begin());
			out.push_back({3,{x,y,z}});
			mp[3*w].insert(x);
			while(!st.empty()){
				x=*st.begin(); st.erase(st.begin());
				y=*st.begin(); st.erase(st.begin());
				out.push_back({2,{x,y}});
				mp[2*w].insert(x);
			}
			mp.erase(mp.begin());
		}
	}
	if(!ok){
		std::cout<<"No"<<"\n";
	}else{
		std::cout<<"Yes"<<"\n";
		std::cout<<(int)out.size()<<"\n";
		for(int i=0;i<(int)out.size();i++){
			std::cout<<out[i].first<<' ';
			for(int j=0;j<out[i].first;j++){
				std::cout<<out[i].second[j]<<' ';
			}
			std::cout<<"\n";
		}
	}
}
int main()
{
 	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cin>>T;while(T--)SOLVE();
	return 0;
}
