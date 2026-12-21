#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10;
#define ll long long
int n,m,s,fa[N];
bool vis[N];
struct edge
{
    int u,v,w;
}e[N];
vector<int> vec[N];
inline void dfs(int u)
{
    vis[u]=1;
    for(auto v:vec[u]) 
        if(!vis[v]) dfs(v);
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
        vec[u].push_back(v);
        e[i]={u,v,w};
    }
    int cnt;
    scanf("%d%d",&s,&cnt);
    dfs(s);
    ++n;
    for(int i=1;i<=n;i++) fa[i]=i;
    while(cnt--) 
    {
        int x;
        scanf("%d",&x);
        fa[x]=n;
    }
    sort(e+1,e+m+1,[](edge A,edge B){return A.w>B.w;});
    for(int i=1;i<=m;i++)
    {
        if(!vis[e[i].u]) continue;
        if(!vis[e[i].v]) continue;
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