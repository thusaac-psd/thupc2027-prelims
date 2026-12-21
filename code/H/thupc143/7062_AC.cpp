#include <iostream>
#include <algorithm>
#include <vector>
#define ll long long 
#define R(a,b,c) for(ll a=b;a<=c;a++)
#define E(a,b,c) for(ll a=b;a>=c;a--)
using namespace std;
vector<ll> g[2000025];
ll A[2000025];
ll B[2000025];
ll a[2000025];
ll F[2000025];
ll G[2000025];
int dfs(ll u,ll fa){
	if(g[u].size()<=1&&u!=1)return 0;
	vector<ll> tt;
	for(auto v:g[u]){
		if(v==fa)continue;
		dfs(v,u); 
		ll ma=max(A[v]-A[u],B[v]-B[u]);
		ll mi=min(A[v]-A[u],B[v]-B[u]);
//		cout<<ma<<" "<<mi<<endl; 
		tt.push_back(max(F[v]+ma,0ll));
		tt.push_back(max(G[v]+mi,0ll));
//		cout<< max(F[v]+ma,0ll)<<" "<<max(G[v]+mi,0ll)<<endl;
	}
	sort(tt.begin(),tt.end(),greater<ll>());
	F[u]=tt[0];
	G[u]=tt[1];
	return 0;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll T;
	cin>>T;
	while(T--){ 
		ll n;
		cin>>n;
		if(n==1){
			ll x;
			cin>>x;
			cout<<abs(x)<<'\n';
			continue;
		} 
		R(i,1,n)g[i].clear();
		R(i,1,n){
			cin>>a[i];
			if(a[i]>=0)A[i]=a[i];
			else A[i]=0;
			if(a[i]<=0)B[i]=-a[i];
			else B[i]=0;
			F[i]=0;
			G[i]=0;
		}
		R(i,1,n-1){
			ll u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u); 
		}
//		R(i,1,n)cout<<A[i]<<" ";
//		cout<<'\n';
//		R(i,1,n)cout<<B[i]<<" ";
//		cout<<'\n'; 
//		R(i,1,n)cout<<F[i]<<" ";
//		cout<<'\n';
//		R(i,1,n)cout<<G[i]<<" ";
//		cout<<'\n'; 
		dfs(1,0);
		cout<<abs(a[1])+F[1]+G[1]<<'\n';
	}
	return 0;
}
/*
1
3
2 -1 2
1 2
2 3
*/