、#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int,int>
#define vi vector<int>
#define pb push_back
#define fi first
#define se second
#define N 2100000
#define inf ((long long)(1e18))
int t,n,a[N],ans;
vi g[N];
inline pr dfs(int x,int fa){//t.fi - t.se +
	vi s1(0),s2(0);
	int mn=0,mx=0,r1=inf;
	for(auto v:g[x]){
		if(v!=fa){
			pr ex=dfs(v,x);
			if(ex.fi>=1){
				s1.pb(ex.fi);
			}
			if(ex.se>=1){
				s2.pb(ex.se);
			}
			mn=max(mn,ex.fi);
			mx=max(mx,ex.se);
		}
	}
	pr up={0,0};
	s1.pb(0);
	s2.pb(0);
	sort(s1.begin(),s1.end());
	sort(s2.begin(),s2.end());
	if(s1.size()>=2){
		a[x]-=s1[s1.size()-2];
		up.fi+=s1[s1.size()-2];
	}
	if(s2.size()>=2){
		a[x]+=s2[s2.size()-2];
		up.se+=s2[s2.size()-2];
	}
	if(mn!=0){
		int p=mn-s1[s1.size()-2],toa=min(p,a[x]);
		toa=max(toa,0LL);
		a[x]-=toa;
		up.fi+=toa;
		ans+=p-toa;
	}
	if(mx!=0){
		int p=mx-s2[s2.size()-2],toa=min(p,-a[x]);
		toa=max(toa,0LL);
		a[x]+=toa;
		up.se+=toa;
		ans+=p-toa;
	}
	if(a[x]>=1){
		up.fi+=a[x];
	}
	if(a[x]<=-1){
		up.se-=a[x];
	}
	return up;
}
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>t;
	while(t--){
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			g[i].clear();
		}
		for(int i=1;i<=n-1;i++){
			int u,v;
			cin>>u>>v;
			g[u].pb(v);
			g[v].pb(u);
		}
		pr t=dfs(1,0);
		cout<<ans+t.fi+t.se<<'\n';
	}
	return 0;
}