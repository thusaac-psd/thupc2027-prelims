#include<bits/stdc++.h>

#define int long long

const int N=300005;

int n,m;
int vis[N];
int v2[N];
std::vector<int> g[N];
std::vector<int> g1[N];
int s,L;
int li[N];

struct Edge{
    int u,v,w;
    friend bool operator<(Edge a,Edge b){
        return a.w>b.w;
    }
};

int fa[N];

int find(int x){
    if(x==fa[x]) return x;
    return fa[x]=find(fa[x]);
}
void merge(int x,int y){
    x=find(x),y=find(y);
    fa[x]=y;
    return;
}

void mrk(int u){
    if(vis[u]) return;
    vis[u]=1;
    for(int v:g[u]) mrk(v);
    return;
}
void rmrk(int u){
    if(v2[u]) return;
    v2[u]=1;
    for(int v:g1[u]) rmrk(v);
    return;
}

int ans;
std::vector<Edge> ve;

signed main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);

    std::cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v,w; std::cin>>u>>v>>w;
        ve.push_back((Edge){u,v,w});
        g[u].push_back(v);
        g1[v].push_back(u);
    }
    std::sort(ve.begin(),ve.end());
    std::cin>>s>>L;
    mrk(s);
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=L;i++)
        std::cin>>li[i],fa[li[i]]=li[1],rmrk(li[i]);

    for(Edge ne:ve){
        if(vis[ne.u]&&vis[ne.v]&&v2[ne.u]&&v2[ne.v]) ans+=ne.w;
    }
    for(Edge ne:ve){
        if((!vis[ne.u])||(!vis[ne.v])) continue;
        if((!v2[ne.u])||(!v2[ne.v])) continue;
        if(find(ne.u)==find(ne.v)) continue;
        ans-=ne.w;
        merge(ne.u,ne.v);
    }

    std::cout<<ans<<'\n';

    return 0;
}
