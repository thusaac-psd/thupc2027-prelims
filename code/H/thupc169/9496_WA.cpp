#include<bits/stdc++.h>

using namespace std;
int n;
int a[2000005];
long long f[2000005],g[2000050],h[2000005],l[2000005];
long long dp[2000005];
struct edge{
    int obj;
    int last;
}e[4000005];
int head[2000005],G;
void link(int u,int v){
    e[++G].obj=v;
    e[G].last=head[u];
    head[u]=G;
}
void dfs(int u,int fa){
    f[u]=g[u]=h[u]=l[u]=0;
    dp[u]=0;
    long long ma2=0,se2=0;
    long long ma=0,se=0;
    for(int i=head[u];i;i=e[i].last){
        int v=e[i].obj;
        if(v==fa)continue;
        dfs(v,u);
        if(f[v]+h[v]>ma)se=ma,ma=f[v]+h[v];
        else if(f[v]+h[v]>se)se=f[v]+h[v];
        
        if(g[v]+l[v]>ma2)se2=ma2,ma2=g[v]+l[v];
        else if(g[v]+l[v]>se2)se2=g[v]+l[v];
    }
    f[u]=se;g[u]=se2;
    long long H=0,L=0;
    if(f[u]-g[u]<a[u])f[u]=g[u]+a[u];
    if(g[u]<f[u]-a[u])g[u]=f[u]-a[u];
    dp[u]=f[u]+g[u];
    for(int i=head[u];i;i=e[i].last){
        int v=e[i].obj;
        if(v==fa)continue;
        dp[u]+=dp[v];
        if(f[v]+h[v]<=f[u]){
            dp[u]-=f[v]+h[v];
            H=max(H,h[v]);
        }
        else H=max(H,f[u]-f[v]),dp[u]-=f[u],h[u]=f[v]+h[v]-f[u];
        if(g[v]+h[v]<=g[u]){
            dp[u]-=g[v]+l[v];
            L=max(L,l[v]);
        }
        else L=max(L,g[u]-g[v]),dp[u]-=g[u],l[u]=g[v]+l[v]-g[u];
    }
    dp[u]+=max(H,L);
    // dp[u]+=H+L;
}
void Solve(){
    scanf("%d",&n);G=0;
    for(int i=1;i<=n;i++)scanf("%d",&a[i]),head[i]=0;
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        link(u,v);
        link(v,u);
    }
    dfs(1,0);
    printf("%lld\n",dp[1]);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)Solve();
    return 0;
}