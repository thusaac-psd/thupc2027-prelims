#include<bits/stdc++.h>
using namespace std;
int n,m;
vector<int>g[300100],g2[301000];
int U[1001000],V[1001000],W[1000100],id[1001000];
int fa[401000];
int F(int x){
    if(x==fa[x])return x;
    return fa[x]=F(fa[x]);
}
bool f1[300100],f2[301000];
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;i++)
        scanf("%d%d%d",&U[i],&V[i],&W[i]),
        g[U[i]].push_back(V[i]);
    int S,L;scanf("%d%d",&S,&L);
    for(int i=1,x;i<=L;i++)scanf("%d",&x),g[x].push_back(n+1),m++,U[m]=x,V[m]=n+1,W[m]=1e9+1;
    for(int i=1;i<=n+1;i++)for(int o:g[i])g2[o].push_back(i);
    for(int i=1;i<=m;i++)id[i]=i;
    sort(id+1,id+m+1,[&](int x,int y){return W[x]>W[y];});
    for(int i=1;i<=n+1;i++)fa[i]=i;
    queue<int>q;
    f1[S]=1;q.push(S);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:g[u])if(!f1[v])f1[v]=1,q.push(v);
    }
    f2[n+1]=1;q.push(n+1);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:g2[u])if(!f2[v])f2[v]=1,q.push(v);
    }
    long long ans=0;
    for(int i=1;i<=m;i++){
        int o=id[i];
        if(f1[U[o]]&&f2[V[o]]){
            int a=F(U[o]),b=F(V[o]);
            if(a!=b)fa[a]=b;
            else ans+=W[o];
        }
    }
    printf("%lld\n",ans);
    return 0;
}