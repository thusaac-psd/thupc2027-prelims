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
int deg[N];
bool vis[N];

int main() {
    T=read();
    while(T--) {
        n=read();
        for(int i=1;i<=n;i++) g[i].clear(),deg[i]=vis[i]=0;
        for(int i=1;i<=n;i++) {
            a[i]=read(),b[i]=-a[i];
            a[i]=max(a[i],0ll),b[i]=max(b[i],0ll);
        }
        for(int i=1;i<n;i++) {
            int u=read(),v=read();
            g[u].push_back(v),g[v].push_back(u);
            deg[u]++,deg[v]++;
        }
        ll ans=0;
        queue<int> q;
        for(int i=1;i<=n;i++) if(deg[i]<=1) q.push(i);
        while(!q.empty()) {
            int u=q.front();
            q.pop();
            if(vis[u]) continue;
            vis[u]=1;
            ans+=a[u]+b[u];
            vector<int> arr;
            for(int v:g[u]) {
                deg[v]--;
                if(deg[v]<=1 && !vis[v]) q.push(v);
                if(vis[v]) {
                    if(a[v]<=a[u]) ans-=a[v];
                    else ans-=a[u],arr.push_back(a[v]-a[u]);
                    if(b[v]<=b[u]) ans-=b[v];
                    else ans-=b[u],arr.push_back(b[v]-b[u]);
                }
            }
            int mx=0,mx2=0;
            for(int i:arr) {
                if(i>mx) mx2=mx,mx=i;
                else if(i>mx2) mx2=i;
            }
            ans+=mx2*2;
            a[u]+=mx2,b[u]+=mx2;
            for(int i:arr) ans-=min(mx2,i);
        }
        printf("%lld\n",ans);
    }
    return 0;
}
