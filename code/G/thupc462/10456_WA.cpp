#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
struct edge{
  int u,v,w;
}e[N],ne[N];
int n,m,s,l;
int num;
int is[N];
vector<int>G1[N],G2[N];
int can1[N],can2[N];
int in[N],know[N];
int deg[N],cntq,cnt;
vector<int>S[N*2];
vector<int>bel[N];
int tot,sz[N];
vector<int>G[N];
int vis[N],dfn[N],low[N],bl[N],cntD;
stack<int>stk;
void tarjan(int u){
  dfn[u]=low[u]=++dfn[0],vis[u]=1;
  stk.push(u);
  for(auto v:G[u]){
    if(!dfn[v]){
      tarjan(v);
      low[u]=min(low[u],low[v]);
    }else if(vis[v])low[u]=min(low[u],dfn[v]);
  }
  if(low[u]==dfn[u]){
    cntD++;
    while(stk.top()!=u){
      bl[stk.top()]=cntD;
      vis[stk.top()]=0;
      stk.pop();
    }
    stk.pop();
    bl[u]=cntD,vis[u]=0;
  }
}
void add(int id,int b){
  S[b].push_back(id),bel[id].push_back(b),sz[b]++;
}
int have[N];
void work(int x){
  for(auto id:S[x]){
    if(!know[id]){
      know[id]=1;
      for(auto y:bel[id]){
        sz[y]--;
        if(sz[y]==1)work(y);
      }
    }
  }
}
signed main(){
  ios::sync_with_stdio(false);
  cin.tie(0);
  cin>>n>>m;
  for(int i=1;i<=m;i++){
    int u,v,w;cin>>u>>v>>w;
    ne[i]={u,v,w};
    G1[u].push_back(v),G2[v].push_back(u);
  }
  cin>>s>>l;
  for(int i=1;i<=l;i++){
    int x;cin>>x;
    is[x]=1;
  }
  queue<int>Q;
  Q.push(s);
  vis[s]=1;
  while(!Q.empty()){
    int u=Q.front();Q.pop();
    for(auto v:G1[u]){
      if(vis[v])continue;
      Q.push(v);
      vis[v]=1;
    }
  }
  memcpy(can1,vis,sizeof(vis));
  memset(vis,0,sizeof(vis));
  for(int i=1;i<=n;i++)if(is[i]){
    vis[i]=1,Q.push(i);
  }
  while(!Q.empty()){
    int u=Q.front();Q.pop();
    for(auto v:G2[u]){
      if(vis[v])continue;
      vis[v]=1,Q.push(v);
    }
  }
  memcpy(can2,vis,sizeof(vis));
  memset(vis,0,sizeof(vis));
  for(int i=1;i<=m;i++){
    if(!can1[ne[i].u]||!can2[ne[i].v])continue;
    e[++cnt]=ne[i];
  }
  sort(e+1,e+cnt+1,[&](auto x,auto y){
    return x.w<y.w;
  });
  for(int i=1;i<=cnt;i++){
    auto [u,v,w]=e[i];
    G[u].push_back(v);
  }
  tarjan(s);
  for(int i=1;i<=n;i++)if(is[i])have[bl[i]]=1;
  for(int i=1;i<=cnt;i++){
    auto [u,v,w]=e[i];
    if(!is[u])add(i,u);
    if(!is[v])add(i,v);
    if(is[u]||is[v])add(i,n+cntD+1);
    if(bl[u]==bl[v])continue;
    int x=bl[u],y=bl[v];
    if(have[x]||have[y])add(i,n+cntD+2);
    if(!have[x])add(i,n+x);
    if(!have[y])add(i,n+y);
  }
  int tt=n+cntD+2;
  for(int i=1;i<=tt;i++){
    if(sz[i]==1)work(i);
  }
  int ans=0;
  for(int i=1;i<=cnt;i++){
    if(know[i]==1)continue;
    ans+=e[i].w;
    know[i]=1;
    for(auto y:bel[i]){
      sz[y]--;
      if(sz[y]==1)work(y);
    }
  }
  cout<<ans<<'\n';
  return 0;
}