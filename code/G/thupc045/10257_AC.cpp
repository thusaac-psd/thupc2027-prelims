#include<bits/stdc++.h>
using namespace std;
const int N=600005;
int n,m;
vector<pair<int,int> >g[N],gg[N];
bool vis1[N],vis2[N];
int fa[N],ff[N];
struct node
{
    int u,v,c;
};
bool cmp(node a,node b)
{
    return a.c>b.c;
}
int find(int x)
{
    if(fa[x]==x)return x;
    return fa[x]=find(fa[x]);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>n>>m;
    vector<node>eg;
    for(int i=1;i<=m;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        eg.push_back({u,v,w});
        g[u].push_back({v,w});
        gg[v].push_back({u,w});
    }
    int s,l;
    cin>>s>>l;
    vector<int>tp;
    for(int i=1;i<=l;i++)
    {
        int x;
        cin>>x;
        tp.push_back(x);
    }
    vis1[s]=1;
    queue<int>q;
    q.push(s);
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        for(auto v:g[u])
        {
            if(vis1[v.first]==0)
            {
                vis1[v.first]=1;
                q.push(v.first);
            }
        }
    }

    for(auto x:tp)
    {
        vis2[x]=1;
        q.push(x);
    }
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        for(auto v:gg[u])
        {
            if(vis2[v.first]==0)
            {
                vis2[v.first]=1;
                q.push(v.first);
            }
        }
    }
    long long ans=0;
    vector<node>pp;
    for(auto x:eg)
    {
        if(vis1[x.u]&&vis2[x.u]&&vis1[x.v]&&vis2[x.v])
        {
            
            ans+=x.c;
            pp.push_back({x.u,x.v,x.c});
        }
    }
    if(vis2[s]==0)
    {
        cout<<0<<'\n';
        return 0;
    }
    int cnt=n;
    if(vis1[s])
    {
        cnt++;
    }
    sort(pp.begin(),pp.end(),cmp);
    for(auto x:tp)
    {
        ff[x]=x;
    }
    for(int i=1;i<=2*n;i++)fa[i]=i;
    for(auto x:pp)
    {
        x.u=find(x.u);
        x.v=find(x.v);
        if(find(x.u)!=find(x.v)&&(ff[x.u]==0||ff[x.v]==0))
        {
            ans-=x.c;
            ff[find(x.u)]|=ff[find(x.v)];
            fa[find(x.v)]=x.u;
        }
    }
    cout<<ans<<'\n';
}