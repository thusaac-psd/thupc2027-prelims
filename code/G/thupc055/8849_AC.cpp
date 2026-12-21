#include <bits/stdc++.h>
#define ll long long
using namespace std;

ll f[300005];
vector<array<ll,2>> vct[300005],g[300005];
ll vis[300005],ed[300005];
const ll inf=1e18;

ll find(ll a){
	if (f[a]!=a)f[a]=find(f[a]);
	return f[a];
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
	vis[0]=3; 
	vv.push_back({0,0,s}); 
	for (ll i=1;i<=n;i++){
		if (ed[i]){
			vv.push_back({inf,i,0});
		}
	}
	sort(vv.begin(),vv.end(),greater<array<ll,3>>());
	ll ans=0;
	for (ll i=0;i<=n;i++)f[i]=i;
	for (auto i:vv){
		if (vis[i[1]]!=3||vis[i[2]]!=3)continue; 
		if (find(i[1])!=find(i[2])){
			f[find(i[1])]=find(i[2]);
		}else{
			ans+=i[0];
		}
	}
	cout<< ans<<"\n";
	return 0;
}

/*
6 7
1 2 99
2 3 1
3 6 99
4 1 2
5 4 99
6 5 99
1 6 999
1 1
6
　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　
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
