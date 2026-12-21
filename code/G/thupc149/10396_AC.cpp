#include<bits/stdc++.h>
using namespace std;
const int N=3e5+5;
int n,m;
struct node{
    int x,y;
    long long w;
}x[N];
int s,l;
int vis[N];
int dfn1[N],dfn2[N];
vector<int>G[N];
vector<int>L[N];
void dfs(int now){
    dfn1[now]=1;
    for(int x:G[now]){
        if(!dfn1[x]) dfs(x);
    }
}
void dfs2(int now){
    dfn2[now]=1;
    for(int x:L[now]){
        if(!dfn2[x])    dfs2(x);
    }
}
int f[N];
int find(int x){
    return (f[x]==x)?x:(f[x]=find(f[x]));
}
bool cmp(node a,node b){
    return a.w<b.w;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        cin>>x[i].x>>x[i].y>>x[i].w;
        G[x[i].x].push_back(x[i].y);
        L[x[i].y].push_back(x[i].x);
    }
    cin>>s>>l;
    for(int i=1;i<=l;i++){
        int xx;
        cin>>xx;
        vis[xx]=1;
        L[n+1].push_back(xx);
    }
    dfs(s);
    dfs2(n+1);
    long long ans=0;
    for(int i=1;i<=m;i++){
        if(!dfn1[x[i].x] || !dfn2[x[i].y]){
            continue;
        }
        ans+=x[i].w;
    }
    for(int i=1;i<=n+1;i++){
        f[i]=i;
    }
    for(int i=1;i<=n;i++){
        if(vis[i])  f[i]=n+1;
    }
    sort(x+1,x+m+1,cmp);
    for(int i=m;i>=1;i--){
        if(!dfn1[x[i].x] || !dfn2[x[i].y])  continue;
        if(find(x[i].x)!=find(x[i].y)){
            f[find(x[i].x)]=find(x[i].y);
            ans-=x[i].w;
        }
    }
    cout<<ans;
    return 0;
}