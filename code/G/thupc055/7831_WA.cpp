#include <bits/stdc++.h>
#define ll long long
using namespace std;

ll in[300005],out[300005];
vector<array<ll,2>> vct[300005],g[300005];
ll vis[300005],ed[300005];
set<array<ll,3>> st[300005],eds;
map<array<ll,3>,ll> lt;

void solve(ll u,ll v,ll w){
	lt[{w,u,v}]=1;
	st[u].erase(st[u].find({u,v,w}));
	st[v].erase(st[v].find({u,v,w}));
	if (ed[u]||ed[v]){
		eds.erase(eds.find({u,v,w}));
	}
	if (!ed[u]&&st[u].size()==1){
		auto z=*st[u].begin();
		solve(z[0],z[1],z[2]);
	}
	if (!ed[v]&&st[v].size()==1){
		auto z=*st[v].begin();
		solve(z[0],z[1],z[2]);
	}
	if (eds.size()==1){
		auto z=*eds.begin();
		solve(z[0],z[1],z[2]);
	}
}

int main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	ll n,m;
	cin>> n >> m;
	vector<array<ll,3>> vv;
	for (ll i=1;i<=m;i++){
		ll u,v,w;
		cin >> u >> v >> w;
		vv.push_back({w,u,v}); 
		vct[u].push_back({v,w});
		g[v].push_back({u,w});
	}
	ll s,l;
	cin >> s >> l;
	queue<ll> q;
	for (ll i=1;i<=l;i++){
		ll x;
		cin >> x;
		ed[x]=1;
		q.push(x);vis[x]=1;
	}
	while (q.size()){
		ll tp=q.front();q.pop();
		for (auto i:g[tp]){
			if (!vis[i[0]]){
				vis[i[0]]=1;
				q.push(i[0]);
			}
		}
	}
	q.push(s);vis[s]|=2;
	while (q.size()){
		ll tp=q.front();q.pop();
		for (auto i:vct[tp]){
			if (!(vis[i[0]]&2)){
				vis[i[0]]|=2;
				q.push(i[0]);
			}
		}
	}
	for (ll i=1;i<=n;i++){
		for (auto j:vct[i]){
			if (vis[i]==3&&vis[j[0]]==3){
				in[j[0]]++,out[i]++;
				st[i].insert({i,j[0],j[1]});
				st[j[0]].insert({i,j[0],j[1]});
				if(ed[j[0]]){
					eds.insert({i,j[0],j[1]});
				}
				if(ed[i]){
					eds.insert({i,j[0],j[1]});
				}
			}
		}
	}
	sort(vv.begin(),vv.end());
	ll ans=0;
	for (ll i=1;i<=n;i++){
		if (vis[i]!=3)continue; 
		if (!ed[i]&&st[i].size()==1){
			auto z=*st[i].begin();
			solve(z[0],z[1],z[2]);
		}
	}
	if (eds.size()==1){
		auto z=*eds.begin();
		solve(z[0],z[1],z[2]);
	}
	for (auto i:vv){
		if (vis[i[1]]!=3||vis[i[2]]!=3)continue; 
		if (lt.count(i))continue;
		
		ans+=i[0];
		solve(i[1],i[2],i[0]);
	}
	cout<< ans<<"\n";
	return 0;
}

/*
　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　
　■■■■■　　　　　■■　　　　　　■■■　　　　　■■■　　　■　　　　■　　　　　■　　　　　■■■■　　　　■■■■　　
　■　　　■■　　　　■■　　　　　■　　■■　　　■　　■■　　■　　　　■　　　　■■　　　　　■　　■■　　■■　　■　　
　■　　　　■　　　　■■　　　　■　　　　■　　■　　　　■　　　■　　■　　　　■■■　　　　■■　　■■　　■　　　■■　
　■　　　　■　　　　■■　　　　■　　　　■　　■　　　　■　　　■　　■　　　　　■■　　　　■　　　■■　　　　　　■■　
　■　　　　■　　　　■■　　　　■　　　　　　　■　　　　　　　　　■■　　　　　　■■　　　　　　　　■■　　　　　　■　　
　■　　　■■　　　　■■　　　　■　　■■■　　■　　■■■　　　　■■　　　　　　■■　　　　　　　■■　　　　　■■■　　
　■■■■■　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　　■■　　　　　　　　■■　
　■　　　　　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　■■　　　　　　　　　　■　
　■　　　　　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　■　　　　　　■　　　■■　
　■　　　　　　　　　■■　　　　■■　　■■　　■■　　■■　　　　■■　　　　　　■■　　　　■　　　　　　　■■　　■■　
　■　　　　　　　　　■■　　　　　　■■■■　　　　■■■■　　　　■■　　　　　　■■　　　　■■■■■■　　　■■■■　　
*/
