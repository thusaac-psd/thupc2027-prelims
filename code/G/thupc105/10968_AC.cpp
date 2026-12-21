#include<bits/stdc++.h>
#define int long long
using namespace std;

int n,m,s,k,ikey[300001],vis[300001],tvis[300001],ans,t,f[300001];
vector<array<int,2>>Map[300001],rMap[300001];
vector<array<int,3>>edge;
vector<int>vec;

int find(int u)
{return(u!=f[u])?f[u]=find(f[u]):u;}

signed main()
{
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++)
    {
        int x,y,w;
        cin>>x>>y>>w;
        Map[x].push_back({y,w});
        rMap[y].push_back({x,w});
    }
    cin>>s>>k;
    for(int i=1;i<=k;i++)
    {
        int u;
        cin>>u;
        vec.push_back(u);
        ikey[u]=tvis[u]=1;
    }
    int h=0;
    while(h<vec.size())
    {
        int u=vec[h++];
        for(auto&[v,w]:rMap[u])
            if(!tvis[v])
                vec.push_back(v),
                tvis[v]=1;
    }
    vec.clear();
    vec.push_back(s);
    vis[s]=1;
    h=0;
    while(h<vec.size())
    {
        int u=vec[h++];
        for(auto&[v,w]:Map[u])
            if(!vis[v])
                vec.push_back(v),
                vis[v]=1;
    }
    for(int i=1;i<=n;i++)
        vis[i]&=tvis[i],
        f[i]=i;
    for(int i=1;i<=n;i++)
        for(auto[j,w]:Map[i])
            if(vis[i]&&vis[j])
                ans+=w,
                edge.push_back({w,i,j});
    sort(edge.begin(),edge.end());
    reverse(edge.begin(),edge.end());
    for(int i=1;i<=n;i++)
        if(vis[i]&&ikey[i])
            t=i;
    for(auto&[w,u,v]:edge)
    {
        if(ikey[u])
            u=t;
        if(ikey[v])
            v=t;
        if(find(u)!=find(v))
            f[f[u]]=f[v],
            ans-=w;
    }
    cout<<ans<<"\n";
}