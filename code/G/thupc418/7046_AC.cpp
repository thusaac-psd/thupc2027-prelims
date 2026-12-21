#include<bits/stdc++.h>
#define N 300005
#define ll long long 
using namespace std;
int n,m;
int u[N],v[N],w[N],vis[N],id[N],f[N];
int s,l,a[N],fl[N],deg[N];
vector<pair<int,int> > e[N];
queue<int> q;
int bvis[N];
void bfs(){
    while(!q.empty()){
        auto u=q.front(); q.pop();
        if(bvis[u]) continue;
        bvis[u]=1;
        for(auto [v,id]:e[u]){
            ++vis[id];
            q.push(v);
        }
    }
}
bool cmp(int x,int y){
    return w[x]<w[y];
}
int fa[N];
int find(int x){
    return x==fa[x]?x:fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;++i) cin>>u[i]>>v[i]>>w[i];
    cin>>s>>l; fl[s]=1;
    for(int i=1;i<=l;++i){
        cin>>a[i];
        fl[a[i]]=2;
    }
    for(int i=1;i<=m;++i) e[u[i]].push_back({v[i],i});
    q.push(s);
    bfs();
    for(int i=1;i<=n;++i) e[i].clear(),bvis[i]=0;
    for(int i=1;i<=m;++i) e[v[i]].push_back({u[i],i});
    for(int i=1;i<=l;++i) q.push(a[i]);
    bfs();
    for(int i=1;i<=m;++i) id[i]=i;
    sort(id+1,id+1+m,cmp);
    // for(int i=1;i<=n;++i) e[i].clear();
    // for(int i=1;i<=m;++i) 
    //     if(vis[i]==2){
    //         if(fl[u[i]]==0||f[v[i]]==0){
    //             ++deg[u[i]],++deg[v[i]];
    //             e[u[i]].push_back({v[i],i});
    //             e[v[i]].push_back({u[i],i});
    //         }
    //     }
    ll ans=0;
    for(int i=1;i<=n;++i) fa[i]=i;
    bool ok=0;
    for(int i=m;i>=1;--i){
        int j=id[i];
        if(vis[j]==2){
            int x=find(u[j]),y=find(v[j]);
            if(fl[x]>fl[y]) swap(x,y);
            if(x!=y){
                if(fl[x]==2&&fl[y]==2){
                    ans+=w[j];
                }else if(fl[x]==1&&fl[y]==2&&ok){
                    ans+=w[j];
                }else{
                    if(fl[x]==1&&fl[y]==2) ok=1;
                    fa[x]=y; 
                }
            }else ans+=w[j];
        }     
    }
    // for(int i=1;i<=m;++i){
    //     int j=id[i];
    //     if(vis[j]==2){
    //         if(fl[u[j]]==0||f[v[j]]==0){
    //             if(f[j]) continue;
    //             f[j]=1,ans+=w[j];
    //             --deg[u[j]],--deg[v[j]];
    //             if(fl[u[j]]==0&&deg[u[j]]==1) q.push(u[j]);
    //             if(fl[v[j]]==0&&deg[v[j]]==1) q.push(v[j]);
    //             while(!q.empty()){
    //                 int us=q.front(); q.pop();
    //                 for(auto [vs,id]:e[us]){
    //                     if(f[id]) continue;
    //                     f[id]=1,--deg[vs];
    //                     if(fl[vs]==0&&deg[vs]==1) q.push(vs);
    //                 }
    //             }
    //         }else ans+=w[j];
    //     }
    // }
    cout<<ans<<'\n';
    return 0;
}