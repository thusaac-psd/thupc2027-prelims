#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int MAXN=2e6+5;
int T,n,a[MAXN];
vector<int> G[MAXN];
LL ans,b[MAXN],c[MAXN];
void dfs(int u,int las) {
    b[u]=c[u]=max(0,-a[u]);
    for(auto v:G[u]) {
        if(v!=las) {
            dfs(v,u);
            int d=a[v]-a[u];
            if(b[u]<b[v]+max(0,d)) c[u]=b[u],b[u]=b[v]+max(0,d);
            else c[u]=max(c[u],b[v]+max(0,d));
            if(b[u]<c[v]+min(0,d)) c[u]=b[u],b[u]=c[v]+min(0,d);
            else c[u]=max(c[u],c[v]+min(0,d));
        }
    }
}
signed main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--) {
        cin>>n;ans=0;
        for(int i=1;i<=n;++i) cin>>a[i],G[i].clear();
        for(int i=2,u,v;i<=n;++i) {
            cin>>u>>v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfs(1,0);
        cout<<a[1]+b[1]+c[1]<<endl;
    }
    return 0;
}
/*
g++ 2.cpp -O2 -std=c++14 -o 2&&2 < in.txt > out.txt
*/
