#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1.5e5+10;
const ll mod=998244353;
int n,sz[N];
map<ll,int>ma;
vector<ll>Hash[N],Hash2[N];
int cnt;
struct graph {
	vector<pair<int,int> >adj[N*101],radj[N*101];
	vector<int>tp;
	vector<int>belong,vis;
	int scccnt;
	inline void add_edge(int u,int v,int w) {
		adj[u].push_back({v,w});
		radj[v].push_back({u,w});
	}
	inline void dfs(int u,int lim) {
		vis[u]=1;
		for(auto v:adj[u]) {
			if(vis[v.first]||v.second<lim)continue;
			dfs(v.first,lim);
		}
		tp.push_back(u);
	}
	inline void rdfs(int u,int lim) {
		vis[u]=1;
		belong[u]=scccnt;
		for(auto v:radj[u]) {
			if(vis[v.first]||v.second<lim)continue;
			rdfs(v.first,lim);
		}
	}
}G;
inline bool check(int v) {
	G.tp.clear();
	G.scccnt=0;
	for(int i=1;i<=cnt;i++)G.vis[i]=0;
	for(int i=1;i<=cnt;i++)if(!G.vis[i])G.dfs(i,v);
	for(int i=1;i<=cnt;i++)G.vis[i]=0;
	for(int i=G.tp.size()-1;i>=0;i--)if(!G.vis[G.tp[i]])G.scccnt++,G.rdfs(G.tp[i],v);
	set<int>s;
	for(int i=1;i<=n;i++)s.insert(G.belong[i]);
	if(s.size()==1)return true;
	else return false;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	cnt=n;
	ll msz=0x3f3f3f3f3f3f3f3f;
	for(int i=1;i<=n;i++) {
		string s;
		cin>>s;
		sz[i]=s.size();
		msz=min(msz,(ll)s.size());
		s='@'+s;
		Hash[i].resize(s.size()+1);
		Hash2[i].resize(s.size()+1);
		Hash[i][0]=0;
		Hash2[i][s.size()]=0;
		for(int j=1;j<s.size();j++)Hash[i][j]=(Hash[i][j-1]*40%mod+s[j]-'a'+1)%mod;
		ll mul=1;
		for(int j=s.size()-1;j>=1;j--)Hash2[i][j]=(Hash2[i][j+1]+(s[j]-'a'+1)*mul%mod)%mod,mul=mul*40%mod;
	}
	if(n==1) {
		cout<<msz<<'\n';
		return 0;
	}
	else if(n==2) {
		int ans=0;
		for(int i=1;i<=msz;i++) {
			if(Hash[1][i]==Hash2[2][sz[2]-i+1]&&Hash2[1][sz[1]-i+1]==Hash[2][i])ans=i;
			else break;
		}
		cout<<ans<<'\n';
		return 0;
	}
	for(int i=1;i<=msz;i++) {
		for(int j=1;j<=n;j++) {
			if(ma[Hash[j][i]]==0)ma[Hash[j][i]]=++cnt;
			G.add_edge(j,ma[Hash[j][i]],i);
			if(ma[Hash2[j][sz[j]-i+1]]==0)ma[Hash2[j][sz[j]-i+1]]=++cnt;
			G.add_edge(ma[Hash2[j][sz[j]-i+1]],j,i);
		}
	}
	G.vis.resize(cnt+3);
	G.belong.resize(cnt+3);
	int l=1,r=msz;
	while(l<=r) {
		int mid=(l+r)/2;
		if(check(mid))l=mid+1;
		else r=mid-1;
	}
	cout<<r<<'\n';
	return 0;
}