#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define pb push_back
#define ll long long
#define int ll
int res=0;
int dfs(int u,int pa,vector<int>&a,vector<vector<int>>&adj) {
    int mx1=abs(a[u]),mx2=abs(a[u]);
    for (int v:adj[u]) {
        if (v==pa)continue;
        int nxt=dfs(v,u,a,adj);
        int tmp=nxt+abs(a[u]-a[v]);
        if (tmp>mx1) {
            mx2=mx1;
            mx1=tmp;
        }
        else if (tmp>mx2) {
            mx2=tmp;
        }
    }
    res=max(res,mx1+mx2);
    return mx1;
}
void solve() {
    res=0;
    int n;
    cin>>n;
    vector<int>a(n+1);
    vector<vector<int>>adj(n+1);
    for (int i=1;i<=n;i++) {
        cin>>a[i];
    }
    for (int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs(1,-1,a,adj);
    cout<<res/2<<endl;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    cin>>t;
    while (t--)solve();
}