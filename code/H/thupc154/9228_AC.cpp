#include<bits/stdc++.h>
#define int long long
using namespace std;
void upd(int &x,int &y,int val){
	if(val>=x){
		y=x;
		x=val;
	}
	else if(val>y){
		y=val;
	}
}
const int nn=2e6+5;
vector<int> e[nn];
int n;
int w[nn];
int t1[nn],t2[nn];
#define pb push_back
void dfs(int x,int fa){
	for(int v:e[x]){
		if(v==fa) continue;
		dfs(v,x);
	}
	if(fa){
		int u=x;
		int dt=w[x]-w[fa];
		int av=t1[x]-min(0ll,dt),bv=t2[x]-max(0ll,dt);
		upd(t1[fa],t2[fa],av),upd(t1[fa],t2[fa],bv);
	}
}
signed main(){
	int t;
	cin>>t;
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>w[i];
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].pb(v),e[v].pb(u);
		}
		if(n==1){
			cout<<abs(w[1])<<"\n";
			continue;
		}
		for(int i=1;i<=n;i++){
			int l=max(0ll,w[i]);
			t1[i]=l,t2[i]=l;
		}
		dfs(1,0);
		cout<<t1[1]+t2[1]-w[1]<<"\n";
		for(int i=1;i<=n;i++) e[i].clear();
	}
	return 0;
}