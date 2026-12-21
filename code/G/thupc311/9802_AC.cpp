#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10;
#define ll long long
int n,m,s,fa[N];
bool vis1[N],vis2[N];
struct edge
{
    int u,v,w;
}e[N];
vector<int> v1[N],v2[N];
inline void dfs1(int u)
{
    vis1[u]=1;
    for(auto v:v1[u]) 
        if(!vis1[v]) dfs1(v);
}
inline void dfs2(int u)
{
    vis2[u]=1;
    for(auto v:v2[u]) 
        if(!vis2[v]) dfs2(v);
}
inline int get(int x){return x==fa[x]?x:fa[x]=get(fa[x]);}
int main()
{
    scanf("%d%d",&n,&m);
    ll sum=0;
    for(int i=1;i<=m;i++)
    {
        int u,v,w;
        scanf("%d%d%d",&u,&v,&w);
        v1[u].push_back(v);
        v2[v].push_back(u);
        e[i]={u,v,w};
    }
    int cnt;
    scanf("%d%d",&s,&cnt);
    dfs1(s);
    ++n;
    for(int i=1;i<=n;i++) fa[i]=i;
    while(cnt--) 
    {
        int x;
        scanf("%d",&x);
        fa[x]=n;dfs2(x);
    }
    sort(e+1,e+m+1,[](edge A,edge B){return A.w>B.w;});
    for(int i=1;i<=m;i++)
    {
        if(!vis1[e[i].u]) continue;
        if(!vis1[e[i].v]) continue;
        if(!vis2[e[i].u]) continue;
        if(!vis2[e[i].v]) continue;
        sum+=e[i].w;
        if(get(e[i].u)!=get(e[i].v)) 
        {
            sum-=e[i].w;
            fa[get(e[i].u)]=get(e[i].v);
        }
    }
    cout<<sum<<endl;
    return 0;
}