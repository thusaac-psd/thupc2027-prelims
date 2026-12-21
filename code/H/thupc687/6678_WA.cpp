#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
constexpr int N=2000005;
int n,a[N];ll f[N],add[N],sub[N];
vector<int>g[N];

void dfs(int u,int fa){
	f[u]=add[u]=sub[u]=0;
	if(g[u].size()==(fa?1:0)){
		if(a[u]>0)sub[u]=a[u];
		else add[u]=-a[u];
		return;
	}
	vector<ll>adds,subs;
	adds.push_back(0);
	subs.push_back(0);
	for(int v:g[u])if(v!=fa){
		dfs(v,u);f[u]+=f[v];
		adds.push_back(add[v]);
		subs.push_back(sub[v]);
	}
	sort(adds.begin(),adds.end(),greater<ll>());
	sort(subs.begin(),subs.end(),greater<ll>());
	add[u]=adds[1];
	sub[u]=subs[1];
	if(a[u]+add[u]-sub[u]>0)sub[u]+=a[u]+add[u]-sub[u];
	if(a[u]+add[u]-sub[u]<0)add[u]-=a[u]+add[u]-sub[u];
	assert(a[u]+add[u]-sub[u]==0);
	if(max(0LL,subs[0]-sub[u])&&max(0LL,adds[0]-add[u])){
		ll delta=min(max(0LL,subs[0]-sub[u]),max(0LL,adds[0]-add[u]));
		sub[u]+=delta;
		add[u]+=delta;
	}
	f[u]+=max(0LL,subs[0]-sub[u]);
	f[u]+=max(0LL,adds[0]-add[u]);
}

int main(){
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;
	while(T--){
		cin>>n;for(int i=1;i<=n;i++)g[i].clear();
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(n==1){
			cout<<abs(a[1])<<'\n';
			continue;
		}
		dfs(1,0);
		cout<<f[1]+add[1]+sub[1]<<'\n';
	}
}