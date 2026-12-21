#include<bits/stdc++.h>
#define N 2000005
#define int long long
using namespace std;
int head[N],idx;
int a[N];
struct edge{
    int v,next;
}e[N<<1];
void add(int u,int v){
    e[++idx].v=v;
    e[idx].next = head[u];
    head[u]=idx;
}
int root,maxd,dis[N];
void dfs(int x,int f){
    if(dis[x] + abs(a[x]) > maxd){
        root = x;
        maxd = dis[x] + abs(a[x]);
    }
    for(int i=head[x];i;i=e[i].next){
        int y=e[i].v;
        if(y==f) continue;        
        dis[y] = dis[x] + abs(a[x] - a[y]);
        dfs(y,x);
    }
    
}
void solve(){
    int n;
    cin>>n;
    idx = 0;
    for(int i=1;i<=n;i++) head[i] = 0;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
        add(v,u);
    }
    maxd = -1;
    root = 0;
    dis[1] = abs(a[1]);
    dfs(1,0);
    dis[root] = abs(a[root]);
    dfs(root,0);
    cout<<maxd/2<<endl;
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        solve( );
    }
    return 0;
}