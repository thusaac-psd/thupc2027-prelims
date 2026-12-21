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
int vis[N];
int can1[N],can2[N];
int in[N],know[N];
int deg[N],cntq,cnt;
vector<int>G[N];
void update(int u){
  for(auto id:G[u]){
    if(know[id])continue;
    know[id]=1;
    if(in[id]){
      cntq--;
      if(cntq==1){
        for(int i=1;i<=cnt;i++){
          know[i]=1;
          auto [u,v,w]=e[i];
          deg[u]--,deg[v]--;
          if(deg[u]==1)update(u);
          if(deg[v]==1)update(v);
        }
        cntq=0; 
      }
      continue;
    }
    auto [x,y,w]=e[id];
    deg[x]--,deg[y]--;
    if(deg[x]==1)update(x);
    if(deg[y]==1)update(y);
  }
}
void workQ(){
  for(int i=1;i<=cnt;i++){
    auto [u,v,w]=e[i];
    deg[u]--,deg[v]--;
    know[i]=1;
    if(deg[u]==1)update(u);
    if(deg[v]==1)update(v);
  }
  cntq=0;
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
  // int cnt=0;
  for(int i=1;i<=m;i++){
    if(!can1[ne[i].u]||!can2[ne[i].v])continue;
    e[++cnt]=ne[i];
  }
  sort(e+1,e+cnt+1,[&](auto x,auto y){
    return x.w<y.w;
  });
  for(int i=1;i<=cnt;i++){
    if(is[e[i].u]||is[e[i].v])cntq++,in[i]=1;
  }
  for(int i=1;i<=cnt;i++){
    G[e[i].u].push_back(i);
    G[e[i].v].push_back(i);
    deg[e[i].u]++,deg[e[i].v]++;
  }
  if(cntq==1){
    workQ();
  }
  int ans=0;
  for(int i=1;i<=cnt;i++){
    if(know[i])continue;
    auto [u,v,w]=e[i];
    if(in[i]){
      cntq--;
      ans+=w;
      know[i]=1;
      if(cntq==1){
        workQ();
      }
      continue;
    }
    know[i]=1;
    deg[u]--;
    if(deg[u]==1)update(u);
    deg[v]--;
    if(deg[v]==1)update(v);
  }
  cout<<ans<<'\n';
  return 0;
}