#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=3e5+10;
int n,m,ans,s,l,Q[N],fa[N];
bool fr[N],to[N];
int find(int x){return x==fa[x]?x:fa[x]=find(fa[x]);}
void merge(int x,int y){
    x=find(x),y=find(y);
    if(x!=y) fa[x]=y;
}
struct edge{int u,v,w;}E[N];
vector<edge> edg;
vector<pair<int,int>> e[N],re[N];
queue<int> q;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1,u,v,w;i<=m;i++){
        cin>>u>>v>>w;
        E[i]={u,v,w};
        e[u].emplace_back(v,w),re[v].emplace_back(u,w);
    }
    cin>>s>>l;
    for(int i=1;i<=l;i++) cin>>Q[i];
    q.push(s),fr[s]=1;
    while(!q.empty()){
        int u=q.front();q.pop();
        for(auto [v,w]:e[u]){
            if(!fr[v]){
                fr[v]=1;
                q.push(v);
            }
        }
    }
    for(int i=1;i<=l;i++) to[Q[i]]=1,q.push(Q[i]);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(auto [v,w]:re[u]){
            if(!to[v]){
                to[v]=1;
                q.push(v);
            }
        }
    }
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=2;i<=l;i++) merge(Q[1],Q[i]);
    for(int i=1;i<=m;i++){
        if(fr[E[i].u]&&to[E[i].v]){
            ans+=E[i].w;
            edg.push_back({find(E[i].u),find(E[i].v),E[i].w});
        }
    }
    sort(edg.begin(),edg.end(),[](edge x,edge y){return x.w>y.w;});
    for(int i=1;i<=n;i++) fa[i]=i;
    for(auto [u,v,w]:edg){
        u=find(u),v=find(v);
        if(u==v) continue;
        ans-=w;
        fa[u]=v;
    }
    cout<<ans<<endl;
    return 0;
}