#include<stdio.h>
#include<iostream>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
const int N=3e5+10;
int n,m,s,l,fa[N],vis[N][2],ans;
int h[N],cnt=1;struct edge{int nxt,y,z;}e[N<<1];
struct node{int x,y,z;};vector <node> a;
inline void add(int x,int y,int z)
    {e[++cnt]={h[x],y,z},h[x]=cnt;}
inline bool cmp(node x,node y){return x.z>y.z;}
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
inline bool merge(int x,int y)
{
    if(find(x)==find(y)) return false;
    fa[fa[x]]=y;return true;
}
void dfs(int x,int o)
{
    vis[x][o]=true;
    for(int i=h[x];i;i=e[i].nxt)
    {
        if((i^o)&1) continue;
        int y=e[i].y;if(!vis[y][o]) dfs(y,o);
    }
}
signed main()
{
    cin.tie(0),cout.tie(0);
    ios::sync_with_stdio(0);
    cin>>n>>m;
    for(int i=1;i<=n;++i) fa[i]=i;
    for(int i=1,x,y,z;i<=m;++i)
    {
        cin>>x>>y>>z;
        add(x,y,z),add(y,x,z);
    }
    cin>>s>>l,dfs(s,0);
    for(int i=1,x;i<=l;++i)
        cin>>x,fa[x]=n+1,dfs(x,1);
    for(int i=2;i<cnt;i+=2)
    {
        int x=e[i^1].y,y=e[i].y,z=e[i].z;
        if(vis[x][0]&&vis[x][1]&&vis[y][0]&&vis[y][1])
            a.push_back({x,y,z});
    }
    sort(a.begin(),a.end(),cmp);
    for(node i:a) if(!merge(i.x,i.y)) ans+=i.z;
    cout<<ans<<'\n';return 0;
}