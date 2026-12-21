#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 4e6+10;
int t,n,ecnt,vcnt;
int adj[N],nxt[N<<1],go[N<<1],in[N];
ll a[N],val[N<<1],dis[N];
void add(int u,int v,ll w)
{
    nxt[++ecnt] = adj[u],adj[u] = ecnt;
    go[ecnt] = v,val[ecnt] = w;
}
void dfs(int u,int fa)
{
    for(int e = adj[u],v;v=go[e],e;e=nxt[e])
    {
        if(v==fa)continue;
        dis[v] = dis[u] + val[e];
        dfs(v,u);
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--)
    {
        cin>>n,vcnt = n;
        for(int i = 1;i<=n;i++)cin>>a[i];
        for(int i = 1,u,v;i<n;i++)
        {
            cin>>u>>v,in[u]++,in[v]++;
            ll w = abs(a[u]-a[v]);
            add(u,v,w),add(v,u,w);
        }
        if(n==1){cout<<abs(a[1])<<"\n";}
        else
        {
            for(int i = 1;i<=n;i++)if(in[i]==1)add(++vcnt,i,abs(a[i])),add(i,vcnt,abs(a[i]));
            dis[1] = 0,dfs(1,1);
            int rt = 1;
            for(int i = 1;i<=vcnt;i++)if(dis[rt]<dis[i])rt=i;
            dis[rt] = 0,dfs(rt,rt);
            for(int i = 1;i<=vcnt;i++)if(dis[rt]<dis[i])rt=i;
            cout<<(dis[rt]/2)<<"\n";
        }
        for(int i = 1;i<=ecnt;i++)nxt[i]=go[i]=val[i]=0;
        for(int i = 1;i<=vcnt;i++)adj[i]=in[i]=a[i]=dis[i]=0;
        vcnt = ecnt = n = 0;
    }
    return 0;
}