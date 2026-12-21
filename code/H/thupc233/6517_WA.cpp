#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int MAXN=2e6+5;
int T,n,a[MAXN];
vector<int> G[MAXN];
LL ans,b[MAXN],c[MAXN];
void dfs(int u,int las) {
    LL sb=0,sc=0,mb1=0,mb2=0,mc1=0,mc2=0;
    for(auto v:G[u]) {
        if(v!=las) {
            dfs(v,u);
            sb+=b[v],sc+=c[v];
            if(b[v]>mb1) mb2=mb1,mb1=b[v];
            else if(b[v]>mb2) mb2=b[v];
            if(c[v]>mc1) mc2=mc1,mc1=c[v];
            else if(c[v]>mc2) mc2=c[v];
        }
    }
    ans=ans-(sb-mb1)-(sc-mc1);
    LL now=a[u]-mb2+mc2;
    mb1-=mb2,mc1-=mc2;
    if(now==0) {
        b[u]=mb2+min(mb1,mc1);
        c[u]=mc2+min(mb1,mc1);
    }
    if(now>0) {
        if(mb1<=now) b[u]=mb2+now,c[u]=mc2,ans+=now-mb1;
        else b[u]=mb2+now+min(mb1-now,mc1),c[u]=mc2+min(mb1-now,mc1);
    }
    if(now<0) {
        now=-now;
        if(mc1<=now) c[u]=mc2+now,b[u]=mb2,ans+=now-mc1;
        else c[u]=mc2+now+min(mc1-now,mb1),b[u]=mb2+min(mc1-now,mb1);
    }
    // cerr<<u<<' '<<now<<' '<<b[u]<<' '<<c[u]<<endl;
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
        cout<<ans<<endl;
    }
    return 0;
}
/*
g++ 2.cpp -O2 -std=c++14 -o 2&&2 < in.txt > out.txt
*/
