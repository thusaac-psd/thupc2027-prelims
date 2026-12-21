//when you use vector or deque,pay attention to the size of it.
//by OldDriverTree
#include<bits/stdc++.h>
//#include<atcoder/all>
//#include<bits/extc++.h>
#define range(vec) vec.begin(),vec.end()
#define tup array<int,3>
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
//using namespace atcoder;
//using namespace __gnu_pbds;
//using mint=modint998244353;
const int N=2001,mod=1e9+7;
int T,n,k,top,ans,dep[N],a[N],s[N],q[N],pos[N],f[N],dis[N],pw[N],pre[N],suf[N];
vector<int> p[N],g[N]; bool awa,st[N];

int read() {
    int x=0; bool _=true; char c=0;
    while (!isdigit(c) ) _&=(c!='-'),c=getchar();
    while (isdigit(c) ) x=x*10+(c&15),c=getchar();
    return _?x:-x;
}
void add(int &x,int y) { (x+=y)>=mod&&(x-=mod); }
void dfs(int u,int fa) {
    s[++top]=u,dep[u]=top;
    if (pos[u]>pos[s[0] ]&&a[u]==a[s[0] ]+dep[u]+k) st[u]=true; else st[u]=false;
    if (awa&&-k/2<=top&&st[u]) p[s[top+k/2+1] ].push_back(u);
    for (int v:g[u]) if (v^fa) dfs(v,u); top--;
}
void dfs2(int u,int fa) {
    f[u]=0; for (int v:g[u]) if (v^fa) dfs2(v,u),add(f[u],(f[v]-p[v].size()+mod)%mod); pre[0]=suf[g[u].size()]=1;
    for (int i=1;i<=g[u].size();i++) pre[i]=pre[i-1]*(g[u][i-1]^fa?p[g[u][i-1] ].size()+1:1)%mod;
    for (int i=g[u].size();i;i--) suf[i-1]=suf[i]*(g[u][i-1]^fa?p[g[u][i-1] ].size()+1:1)%mod;
    for (int i=0;i<g[u].size();i++) if (g[u][i]^fa)
    add(f[u],(f[g[u][i] ]-p[g[u][i] ].size()+mod)*(pre[i]*suf[i+1]%mod-1)%mod);
    add(f[u],pre[g[u].size()]-1),add(f[u],p[u].size() );
}
void dfs3(int u,int fa)
{
    for (int v:g[u]) if (v^fa) {
        dis[v]=dis[u]+st[v],dfs3(v,u);
        if (st[v]) add(ans,pw[dis[u] ]);
    }
}
main()
{
    T=read(),top=-1;
    while (T--)
    {
        n=read(),k=read(),pw[0]=1;
        for (int i=1;i<n;i++) {
            int x=read(),y=read();
            g[x].push_back(y),g[y].push_back(x);
        }
        for (int i=1;i<=n;i++) a[i]=read(),q[i]=i,pw[i]=pw[i-1]*2%mod;
        if (k>=0||k%2) awa=false; else awa=true;
        sort(q+1,q+n+1,[&](int x,int y){ return a[x]<a[y]; });
        for (int i=1;i<=n;i++) pos[q[i] ]=i;
        for (int i=1;i<=n;i++)
        {
            int x=q[i]; add(ans,1),dfs(x,0);
            if (!awa&&k) {
                for (int j=1;j<=n;j++)
                if (st[j]) add(ans,1); continue;
            }
            else if (!k) dis[x]=0,dfs3(x,0);
            else dfs2(x,0),add(ans,f[x]);
            for (int j=1;j<=n;j++) p[j].clear();
        }
        for (int i=1;i<=n;i++) g[i].clear();
        printf("%lld\n",ans),ans=0;
    }
    return 0;
}