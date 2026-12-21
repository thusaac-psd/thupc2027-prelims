#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e3+5;
const long long mod=1e9+7;
int jc[N],inv[N];
long long qpow(long long x,int y)
{
    long long an=1;
    while(y)
    {
        if(y&1)an=an*x%mod;
        x=x*x%mod;y>>=1;
    }
    return an;
}
int C(int a,int b)
{
    return jc[a]*inv[b]%mod*inv[a-b]%mod;
}
int t1[]={0,2,3,6,7};
int t2[]={0,1,3,5,7};
int t3[]={4,5,6,7};
struct Edge{
    int v,nxt;
}edge[N<<1];
int head[N],tot=0;
void addedge(int u,int v)
{
    tot++;
    edge[tot].v=v;
    edge[tot].nxt=head[u];
    head[u]=tot;
}
int n,k;
long long a[N];
int f[N][15],depth[N],sz[N],hv[N];
void dfs(int u,int fa)
{
    f[u][0]=fa;
    for(int i=1;i<=11;i++)
        f[u][i]=f[f[u][i-1]][i-1];
    depth[u]=depth[fa]+1;
    sz[u]=1;
    for(int i=head[u];i;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[hv[u]])hv[u]=v;
    }
}
long long ans;
void dfs2(int u,int rt,int dep,int x,int fa,int length)
{
    if(a[u]-dep==x)
    {
        ans+=qpow(2,length);
        ans%=mod;length++;
    }
    for(int i=head[u];i;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa)continue;
        dfs2(v,rt,dep+1,x,u,length);
    }
}
set<int> tong[N],big[N],small[N];
map<int,int> tmp;set<int> tb,ts;
void dfs3(int u,int rt,int dep,int x,int fa)
{
    if(dep==x)
    {
        if(!tong[rt].count(a[u]))
            tmp[a[u]]++,tong[rt].insert(a[u]);
    }
    for(int i=head[u];i;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa)continue;
        dfs3(v,rt,dep+1,x,u);
    }
}
void dfs32(int u,int rt,int dep,int x,int fa)
{
    //cerr<<u<<" "<<rt<<" "<<endl;
    if(dep>x)
    {
        if(!big[rt].count(a[u]-(dep-x))&&tmp.find(a[u]-(dep-x))!=tmp.end())
        {
            big[rt].insert(a[u]-(dep-x));
            if(!tong[rt].count(a[u]-(dep-x)))tb.insert(a[u]-(dep-x));
        }
        if(!small[rt].count(a[u]+(dep-x))&&tmp.find(a[u]+(dep-x))!=tmp.end())
        {
            small[rt].insert(a[u]+(dep-x));
            if(!tong[rt].count(a[u]+dep-x))ts.insert(a[u]+(dep-x));
        }
    }
    for(int i=head[u];i;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa)continue;
        dfs32(v,rt,dep+1,x,u);
    }
}
int lca(int u,int v)
{
    if(depth[u]<depth[v])swap(u,v);
    for(int i=11;i>=0;i--)
        if(depth[f[u][i]]>=depth[v])u=f[u][i];
    if(u==v)return u;
    for(int i=11;i>=0;i--)
        if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
    return f[u][0];
}
void init()
{
    tot=0;
    for(int i=1;i<=n;i++)
        head[i]=0,hv[i]=0;
}
void solve()
{
    cin>>n>>k;init();
    for(int i=1;i<n;i++)
    {
        int u,v;cin>>u>>v;
        addedge(u,v);addedge(v,u);
    }
    for(int i=1;i<=n;i++)
        cin>>a[i];
    ans=n;
    dfs(1,0);
    if(k>0)
    {
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
            {
                int t=lca(i,j);
                if(abs(a[i]-a[j])==depth[i]+depth[j]-depth[t]*2+k)ans++;
            }
        cout<<ans<<"\n";
    }
    else if(k==0)
    {
        for(int u=1;u<=n;u++)
        {
            for(int i=head[u];i;i=edge[i].nxt)
            {
                int v=edge[i].v;
                dfs2(v,u,1,a[u],u,0);
            }
        }
        cout<<ans<<"\n";
    }
    else
    {
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
            {
                int t=lca(i,j);
                if(abs(a[i]-a[j])==depth[i]+depth[j]-depth[t]*2+k)ans++;
            }
        //cerr<<ans<<endl;
        if(k%2==0)
        {
            for(int u=1;u<=n;u++)
            {
                for(int i=head[u];i;i=edge[i].nxt)
                {
                    int v=edge[i].v;
                    dfs3(v,v,1,-k/2,u);
                }
                for(int i=head[u];i;i=edge[i].nxt)
                {
                    int v=edge[i].v;
                    dfs32(v,v,1,-k/2,u);
                }
                for(auto &[x,y]:tmp)
                {
                    if(y+tb.count(x)+ts.count(x)<3)continue;
                    //cerr<<u<<" "<<x<<endl;
                    int cnt[8];
                    for(int i=0;i<=7;i++)cnt[i]=0;
                    for(int i=head[u];i;i=edge[i].nxt)
                    {
                        int v=edge[i].v;
                        int t=0;
                        if(tong[v].count(x))t+=4;
                        if(big[v].count(x))t+=2;
                        if(small[v].count(x))t++;
                        cnt[t]++;
                        //cerr<<u<<" "<<v<<" "<<t<<endl;
                    }
                    int tg=0,an=1;
                    for(int i=0;i<5;i++)
                    {
                        if(i!=0&&!cnt[t1[i]])continue;
                        if(i!=0)tg++,an*=cnt[t1[i]],an%=mod,cnt[t1[i]]--;
                        for(int j=0;j<5;j++)
                        {
                            if(j!=0&&!cnt[t2[j]])continue;
                            if(j!=0)tg++,an*=cnt[t2[j]],an%=mod,cnt[t2[j]]--;
                            int ct=0;
                            for(int k=0;k<4;k++)
                                ct+=cnt[t3[k]];
                            //cerr<<ct<<endl;
                            if(ct+tg>=3)
                            {
                                int ttt=qpow(2,ct);
                                for(int k=0;k<=2-tg;k++)
                                {
                                    ttt-=C(ct,k);
                                    ttt=(ttt%mod+mod)%mod;
                                }
                                //cerr<<ttt<<" "<<ans<<endl;
                                ans+=ttt;ans%=mod;
                            }
                            if(j!=0)tg++,cnt[t2[j]]++,an*=qpow(cnt[t2[j]],mod-2),an%=mod;
                        }
                        if(i!=0)tg++,cnt[t1[i]]++,an*=qpow(cnt[t1[i]],mod-2),an%=mod;
                    }
                }
                for(int i=head[u];i;i=edge[i].nxt)
                {
                    int v=edge[i].v;
                    tong[v].clear();big[v].clear();small[v].clear();
                }
                tmp.clear();tb.clear();ts.clear();
            }
        }
        cout<<ans<<"\n";
    }
}
signed main()
{
    jc[0]=1;
    for(int i=1;i<=N-5;i++)
        jc[i]=jc[i-1]*i%mod;
    inv[N-5]=qpow(jc[N-5],mod-2);
    for(int i=N-6;i>=0;i--)
        inv[i]=inv[i+1]*(i+1)%mod;
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)
        solve();
    return 0;
}