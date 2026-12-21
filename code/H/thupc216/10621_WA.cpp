#include<bits/stdc++.h>
using namespace std;
#define ll long long
mt19937 rr(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l,int r){
	return rr()%(r-l+1)+l;
}
const ll N=2e6+10;
ll n;
ll ans=0;
vector<ll>e[N];
ll a[N];
#define T pair<ll,ll>
#define fi first
#define se second
#define mk make_pair
inline T dfs(ll x,ll fa){	
	vector<ll>u,v;
	for(auto o:e[x]){
		if(o==fa)continue;
		T tem=dfs(o,x);
		u.emplace_back(tem.fi);
		v.emplace_back(tem.se);
	}sort(u.begin(),u.end());
	sort(v.begin(),v.end());
	ll t1=0,t2=0;
	if(u.size()>=2)t1=u[u.size()-2];
	if(v.size()>=2)t2=v[v.size()-2];
	for(auto o:u)ans-=min(o,t1);
	for(auto o:v)ans-=min(o,t2); 
	if(a[x]+t1-t2<0){
		if(!u.empty())ans-=min(-(a[x]+t1-t2), u.back()-t1); 
		t1+=(-(a[x]+t1-t2));
	}else {
		if(!v.empty())ans-=min((a[x]+t1-t2), v.back()-t2); 
		t2+=((a[x]+t1-t2));
	}
	ans+=t1+t2;
	if(!u.empty()&&!v.empty()){
		ll tt=min(u.back()-t1,v.back()-t2);
		tt=max(tt,0ll); 
		t1+=tt;t2+=tt;
	}
	return mk(t1,t2);
}
int main(){
//	freopen("test1.in","r",stdin);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	ll ti;cin>>ti;while(ti--){
		ans=0;
		cin>>n;for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<n;i++){
			ll u,v;cin>>u>>v;
			e[u].emplace_back(v);e[v].emplace_back(u);
		}
		ll anss=1e18;
		for(int i=1;i<=50;i++){
			ans=0;
			dfs(rnd(1,n),0);
			anss=min(anss,ans);
		}
		cout<<anss<<'\n';	
	}return 0;
}
