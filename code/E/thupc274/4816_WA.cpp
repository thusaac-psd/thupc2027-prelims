#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
using std::endl;
typedef long long ll;
typedef __int128 lll;
typedef long double ld;
const int maxn=1e9+7;
ll n;
std::string s;
std::vector<pair<ll,ll>> out;
std::vector<ll> vec,lv,rv;
std::map<pair<ll,ll>,ll> mp;
void dfs(ll l,ll r){
	if(l+1==r||l==r){
		return ;
	}
	ll mid=(l+r)/2;
	ll lm=(l+mid)/2;
	ll rm=(mid+1+r)/2;
	out.push_back(make_pair(lm+1,rm));
	vec.push_back(mid);
	lv.push_back(l);
	rv.push_back(r);
	dfs(l,mid); dfs(mid+1,r);
}
ll solve(ll l,ll r){
	if(l==r){
		return l;
	}
	ll mid=(l+r)>>1;
//	std::cout<<"dfs "<<l<<' '<<mid<<' '<<r<<"\n";
	if(mp[make_pair(l,mid)]==1){
		return solve(l,mid);
	}else{
		return solve(mid+1,r);
	}
}
int main()
{
	std::cin>>n;
	out.push_back(make_pair(1,(1+n)/2));
	vec.push_back(0);
	lv.push_back(0);
	rv.push_back(0);
	dfs(1,n);
	std::cout<<(int)out.size()<<endl;
	for(int i=0;i<(int)out.size();i++){
		std::cout<<out[i].first<<' '<<out[i].second<<endl;
	}
	std::cin>>s;
	for(int i=0;i<(int)s.size();i++){
		if(s[i]=='1'){
			mp[out[i]]=1;
			if(i!=0){
				mp[make_pair(out[i].first,vec[i])]=1;
				mp[make_pair(vec[i]+1,out[i].second)]=1;
//				std::cout<<"color "<<out[i].first<<' '<<vec[i]<<' '<<out[i].second<<"\n";
			}
		}else{
			if(i==0){
				mp[make_pair(out[0].second+1,n)]=1;
			}else{
				mp[make_pair(lv[i],out[i].first-1)]=1;
				mp[make_pair(out[i].second+1,rv[i])]=1;
			}
		}
	}
	std::cout<<solve(1,n)<<endl;
	return 0;
}
