#include<bits/stdc++.h>
using namespace std;
#define int long long 
struct node{
    int x,y,z;
};
node a[1001001];
// int  n,m;
vector<pair<int,int> >g[1001001],h[1001001];
int d[1001001];
int fa[1001001];
int n,m,used[1001001],uk[1001001];
int s,nn,uk2[1001001];
int ans;
int tot;
queue<int>q;
void add(int x,int y,int z){
    a[++tot]={x,y,z};
}
int find(int x){
    if(fa[x]==x)return x;
    return fa[x]=find(fa[x]);
}
bool cmp(node x,node y){
    return x.z>y.z;
}
void bing(int x,int y){
    x=find(x),y=find(y);fa[x]=y;
}
void dfs(int x){
    uk[x]=1;
    for (auto [y,z]:g[x])
    if(!uk[y]){
        dfs(y);
    }
}
void dfs2(int x){
    uk2[x]=1;
    for (auto [y,z]:h[x])
    if(!uk2[y])dfs2(y);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for (int i=1,x,y,z;i<=m;i++)
    cin>>x>>y>>z,g[x].push_back({y,z}),h[y].push_back({x,z}),ans+=z;
    cin>>s>>nn;
    for (int i=1;i<=n;i++)fa[i]=i;
    int pre=-1;
    for (int i=1,x;i<=nn;i++){
        cin>>x,used[x]=1;
        if(pre==-1)pre=x;
        else bing(pre,x);
        dfs2(x);
    }
    dfs(s);
    for (int i=1;i<=n;i++)
    if(uk[i]&&uk2[i])uk[i]=0;
    else uk[i]=1;
    for  (int i=1;i<=n;i++){
        for (auto [j,z]:g[i])
        if(!uk[j]&&!uk[i])add(i,j,z);
        else ans-=z;
    }
    sort(a+1,a+tot+1,cmp);
    for (int i=1;i<=tot;i++)
    if(find(a[i].x)!=find(a[i].y)){
        int x=find(a[i].x);
        int y=find(a[i].y);
        fa[x]=y;ans-=a[i].z;
    }
    cout<<ans<<"\n";
}