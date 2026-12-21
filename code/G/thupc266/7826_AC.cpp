#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=3e5+10;
struct node
{
    int u,v,w;
}e[N];
int a[N],b[N];
vector<int> e1[N],e2[N];
int fa[N];
queue<int> q;
int find(int u)
{
    if(fa[u]==u) return u;
    return fa[u]=find(fa[u]);
}
bool mg(int u,int v)
{
    int fx=find(u),fy=find(v);
    if(fx==fy) return 0;
    fa[fx]=fy;
    return 1;
}
bool cmp(node x,node y){return x.w>y.w;}
void bfs(vector<int> e[],int *vis)
{
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        for(int v:e[u])
            if(!vis[v]) vis[v]=1,q.push(v);
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int n,m,s,l,rt=0,ans=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        fa[i]=i;
    for(int i=1;i<=m;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        e[i]={u,v,w},e1[u].push_back(v),e2[v].push_back(u);
    }
    sort(e+1,e+1+m,cmp);
    cin>>s>>l;
    a[s]=1,q.push(s);
    bfs(e1,a);
    for(int i=1;i<=l;i++)
    {
        int x;
        cin>>x;
        if(!rt) rt=x;
        mg(rt,x),b[x]=1,q.push(x);
    }
    bfs(e2,b);
    for(int i=1;i<=m;i++)
    {
        int u=e[i].u,v=e[i].v;
        if(!a[u]||!b[v]) continue;
        if(!mg(u,v)) ans+=e[i].w;
    }
    cout<<ans;
    return 0;
}