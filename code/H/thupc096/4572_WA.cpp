#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define endl '\n'
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int cas,n,a[2000009],px[2000009],py[2000009],res;
vector<int> g[2000009];
void dfs(int u,int f){
	vector<int> dn={0,0};
	for(int v:g[u])if(v!=f){
		dfs(v,u);
		dn.push_back(max(0ll,px[v]-px[u]));
		dn.push_back(max(0ll,py[v]-py[u]));
	}
	sort(dn.begin(),dn.end());
	int ad=dn[(int)dn.size()-2];
	px[u]+=ad;py[u]+=ad;
}
void dfs2(int u,int f){
	if(f){
		int ad=min(max(0ll,px[f]-px[u]),max(0ll,py[f]-py[u]));
		px[u]+=ad;py[u]+=ad;
	}
	res+=px[u];res+=py[u];
	if(f)res-=min(px[u],px[f]),res-=min(py[u],py[f]);
	for(int v:g[u])if(v!=f)dfs2(v,u);
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>cas;
	while(cas--){
		cin>>n;res=0;
		for(int i=1;i<=n;i++)cin>>a[i],g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			if(a[i]>=0)px[i]=a[i],py[i]=0;
			else px[i]=0,py[i]=-a[i];
		}
		dfs(1,0);
		// for(int i=1;i<=n;i++)cout<<px[i]<<' '<<py[i]<<endl;
		dfs2(1,0);
		cout<<res<<endl;
	}
	return 0;
}

