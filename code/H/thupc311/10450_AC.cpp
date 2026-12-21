
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e6+10;
const ll INF=(1LL<<60);
int n,tot,head[N],to[N<<1],nxt[N<<1];
int fa[N],ord[N];
ll a[N],f[N][3];
inline void add(int u,int v)
{
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}
inline void solve()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]),head[i]=0;
    tot=0;
    for(int i=1;i<n;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        add(u,v);
        add(v,u);
    }
    int cnt=1;
    ord[1]=1;
    fa[1]=0;
    for(int i=1;i<=cnt;i++)
    {
        int u=ord[i];
        for(int j=head[u];j;j=nxt[j])
        {
            int v=to[j];
            if(v==fa[u]) continue;
            fa[v]=u;
            ord[++cnt]=v;
        }
    }
    for(int i=n;i>=1;i--)
    {
        int u=ord[i];
        ll g[3]={0,-INF,-INF};
        for(int j=head[u];j;j=nxt[j])
        {
            int v=to[j];
            if(fa[v]!=u) continue;
            ll A=max(-a[v],0LL)-max(-a[u],0LL);
            ll B=max(a[v],0LL)-max(a[u],0LL);
            ll w1=max(A,B),w2=min(A,B);
            ll val[3]={
                f[v][0],
                f[v][1]+w1,
                f[v][2]+w1+w2
            };
            ll h[3]={-INF,-INF,-INF};
            for(int k=0;k<=2;k++)
                for(int l=0;l<=k;l++)
                    if(g[k-l]>-INF/2&&val[l]>-INF/2)
                        h[k]=max(h[k],g[k-l]+val[l]);
            for(int k=0;k<=2;k++) g[k]=h[k];
        }
        f[u][0]=g[0];
        f[u][1]=max(g[0],g[1]);
        f[u][2]=max({g[0],g[1],g[2]});
    }
    printf("%lld\n",llabs(a[1])+f[1][2]);
}
int main()
{
    int T;
    scanf("%d",&T);
    while(T--) solve();
    return 0;
}
