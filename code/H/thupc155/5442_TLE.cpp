#include <bits/stdc++.h>
using namespace std;
const int N=2e6+10;
typedef long long ll;

int read() {
    int s=0;
    char c=getchar();
    bool f=0;
    while(c<'0' || c>'9') f|=c=='-',c=getchar();
    while(c>='0' && c<='9') s=s*10+c-'0',c=getchar();
    return f? -s:s;
}

int T;
int n;
ll a[N],b[N];
vector<int> g[N];
pair<int,int> e[N];
int dfn[N],num,rnk[N];

bool upd(int u) {
    ll mx=0,mx2=0;
    for(int v:g[u]) {
        if(a[v]>a[u]) {
            if(a[v]-a[u]>mx) mx2=mx,mx=a[v]-a[u];
            else mx2=max(mx2,a[v]-a[u]);
        }
        if(b[v]>b[u]) {
            if(b[v]-b[u]>mx) mx2=mx,mx=b[v]-b[u];
            else mx2=max(mx2,b[v]-b[u]);
        }
    }
    a[u]+=mx2,b[u]+=mx2;
    return mx2>0;
}

void dfs(int u,int fa) {
    dfn[u]=++num,rnk[num]=u;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u);
    }
}

int main() {
    T=read();
    while(T--) {
        n=read();
        for(int i=1;i<=n;i++) g[i].clear();
        for(int i=1;i<=n;i++) {
            a[i]=read(),b[i]=-a[i];
            a[i]=max(a[i],0ll),b[i]=max(b[i],0ll);
        }
        for(int i=1;i<n;i++) {
            int u=read(),v=read();
            e[i]={u,v};
            g[u].push_back(v),g[v].push_back(u);
        }
        num=0;
        dfs(1,0);
        while(true) {
            bool fl=0;
            for(int i=1;i<=n;i++) fl|=upd(rnk[i]);
            for(int i=n;i>=1;i--) fl|=upd(rnk[i]);
            if(!fl) break;
        }
        ll ans=0;
        for(int i=1;i<=n;i++) ans+=a[i]+b[i];
        for(int i=1;i<n;i++) {
            int u=e[i].first,v=e[i].second;
            ans-=min(a[u],a[v])+min(b[u],b[v]);
        }
        printf("%lld\n",ans);
    }
    return 0;
}
