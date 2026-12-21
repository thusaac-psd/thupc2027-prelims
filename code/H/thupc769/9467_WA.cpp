#include<bits/stdc++.h>
#define ll long long
#define int long long
using namespace std;
#ifdef LOCAL
#define debug(x) cerr<<x<<'\n'
#else
#define debug(x)
#endif
struct node{
	int u,val;
	bool operator < (const node _) const{
		return val<_.val;
	}
};
const int MAXN=2e6+10;
int T;
int n,a[MAXN],b[MAXN],va[MAXN],vb[MAXN];
vector<int> adj[MAXN];
priority_queue<node> pq;
int mx1[MAXN],s1[MAXN],mx2[MAXN];
int A[MAXN],B[MAXN];
bool vis[MAXN];
ll ans;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;ans=0;
		for(int i=1;i<=n;i++){
			int c;
			cin>>c;
			if(c>0) a[i]=c,b[i]=0;
			else b[i]=-c,a[i]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
		for(int u=1;u<=n;u++){
			mx1[u]=mx2[u]=s1[u]=0;
			for(int v:adj[u]){
				if(a[v]>mx1[u]){
					mx2[u]=mx1[u];
					mx1[u]=a[v];
					s1[u]=v;
				}
				else if(a[v]>mx2[u]){
					mx2[u]=a[v];
				}
			}
			va[u]=max(a[u],mx2[u]);
			pq.push(node{u,va[u]});
		}
		for(int i=1;i<=n;i++) vis[i]=0;
		while(pq.size()){
			int u=pq.top().u;
			pq.pop();
			if(vis[u]) continue;
			vis[u]=1;
			for(int v:adj[u]){
				if(va[u]>mx1[v]){
					if(s1[v]==u){
						mx1[v]=va[u];
					}
					else{
						mx2[v]=mx1[v];
						mx1[v]=va[u];
						s1[v]=u;
					}
				}
				else if(va[u]>mx2[v]){
					if(s1[v]!=u) mx2[v]=va[u];
				}
				if(va[v]!=max(a[v],mx2[v])){
					va[v]=max(a[v],mx2[v]);
					pq.push(node{v,va[v]});
				}
			}
		}
		for(int u=1;u<=n;u++){
			mx1[u]=mx2[u]=s1[u]=0;
			for(int v:adj[u]){
				if(b[v]>mx1[u]){
					mx2[u]=mx1[u];
					mx1[u]=b[v];
					s1[u]=v;
				}
				else if(b[v]>mx2[u]){
					mx2[u]=b[v];
				}
			}
			vb[u]=max(b[u],mx2[u]);
			pq.push(node{u,vb[u]});
		}
		for(int i=1;i<=n;i++) vis[i]=0;
		while(pq.size()){
			int u=pq.top().u;
			pq.pop();
			if(vis[u]) continue;
			vis[u]=1;
			for(int v:adj[u]){
				if(vb[u]>mx1[v]){
					if(s1[v]==u){
						mx1[v]=vb[u];
					}
					else{
						mx2[v]=mx1[v];
						mx1[v]=vb[u];
						s1[v]=u;
					}
				}
				else if(vb[u]>mx2[v]){
					if(s1[v]!=u) mx2[v]=vb[u];
				}
				if(vb[v]!=max(b[v],mx2[v])){
					vb[v]=max(b[v],mx2[v]);
					pq.push(node{v,vb[v]});
				}
			}
		}
		for(int i=1;i<=n;i++){
			A[i]=va[i];B[i]=vb[i];
			int s=A[i]-B[i]-a[i]+b[i];
			if(s<0)A[i]-=s;
			else B[i]+=s;
		}
		for(int u=1;u<=n;u++){
			ans+=A[u];
			for(int v:adj[u]){
				if(u>v){
					ans-=min(A[u],A[v]);
				}
			}
		}
		for(int u=1;u<=n;u++){
			ans+=B[u];
			for(int v:adj[u]){
				if(u>v){
					ans-=min(B[u],B[v]);
				}
			}
		}
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++) adj[i].clear();
	}
	return 0;
}
/*
3
2 -1 2
1 2
2 3
*/