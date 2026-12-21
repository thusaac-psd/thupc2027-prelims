#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int maxn = 3e5+10;

vector<int> g[maxn] , rg[maxn];
int q[maxn];

void addedge(int x,int y){
    g[x].push_back(y);
    rg[y].push_back(x);
}

struct node{
    int x,y;
    ll w;
    bool friend operator <(const node &a,const node &b){
        return a.w>b.w;
    }
}e[maxn];

int f[maxn];
int siz[maxn];
int find(int x){
    if(f[x]==x) return x;
    return f[x]=find(f[x]);
}
bool merge(int x,int y){
    if( (x=find(x)) == (y=find(y))) return false;
    if(siz[x] < siz[y]) swap(x,y);

    f[y]=x;
    siz[x]+=siz[y];

    return true;
}




int n,m;
int s,l;

bool vis1[maxn] , vis2[maxn];

void dfs1(int x){
    vis1[x]=true;
    for(auto v:g[x]){
        if(vis1[v]==false) dfs1(v);
    }
}
void dfs2(int x){
    vis2[x]=true;
    for(auto v:rg[x]){
        if(vis2[v]==false) dfs2(v);
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin>>n>>m;

    for(int i=1;i<=n;i++){
        f[i]=i;
        siz[i]=1;
    }

    for(int i=1;i<=m;i++){
        ll x,y,w;
        cin>>x>>y>>w;
        e[i].x=x , e[i].y=y , e[i].w=w;
        addedge(x,y);
    }

    cin>>s>>l;
    for(int i=1;i<=l;i++)cin>>q[i];

    dfs1(s);
    for(int i=1;i<=l;i++){
        if(!vis2[q[i]]) dfs2(q[i]);
    }

    int rt=0;
    for(int i=1;i<=l;i++){
        int &u=q[i];
        if(!vis1[u]) continue;
        if(rt==0) rt=u;
        else{
            merge(u,rt);
        }
    }

    sort(e+1,e+1+m);

    ll ans=0;
    for(int i=1;i<=m;i++){
        int &x=e[i].x , &y=e[i].y;
        ll  &w=e[i].w;

        if(!vis1[x] || !vis2[x] || !vis1[y] || !vis2[y]) continue;

        if(!merge(x,y)){
            ans+=w;
        }
    }

    cout<<ans<<"\n";


    return 0;
}