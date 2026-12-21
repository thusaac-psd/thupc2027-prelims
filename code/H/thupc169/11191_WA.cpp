#include<bits/stdc++.h>

using namespace std;
int n;
int a[2000005];
long long f[2000005],g[2000050],h[2000005];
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
    f[u]=g[u]=h[u]=0;
    dp[u]=0;
    long long ma2=0,se2=0;
    long long ma=0,se=0;
    for(int i=head[u];i;i=e[i].last){
        int v=e[i].obj;
        if(v==fa)continue;
        dfs(v,u);
        if(f[v]+h[v]>ma)se=ma,ma=f[v]+h[v];
        else if(f[v]+h[v]>se)se=f[v]+h[v];
        
        if(g[v]+h[v]>ma2)se2=ma2,ma2=g[v]+h[v];
        else if(g[v]+h[v]>se2)se2=g[v]+h[v];
    }
    f[u]=se;g[u]=se2;
    if(f[u]-g[u]<a[u])f[u]=g[u]+a[u];
    if(g[u]<f[u]-a[u])g[u]=f[u]-a[u];
    dp[u]=f[u]+g[u];
    long long H=0,L=0;
    for(int i=head[u];i;i=e[i].last){
        int v=e[i].obj;
        if(v==fa)continue;
        dp[u]+=dp[v];
        long long x=f[u],y=g[u];
        if(x>=f[v]){
            dp[u]-=f[v];
            x-=f[v];
            f[v]=0;
        }
        else dp[u]-=x,f[v]-=x,x=0;
        if(y>=g[v]){
            dp[u]-=g[v];
            y-=g[v];
            g[v]=0;
        }
        else dp[u]-=y,g[v]-=y,y=0;
        x=min(x,y);
        if(x>=h[v])x-=h[v],dp[u]-=h[v],h[v]=0;
        else dp[u]-=x,h[v]-=x,x=0;
        if(f[v]==0)L=max(L,h[v]+g[v]);
        else H=max(H,h[v]+f[v]);
    }
    // dp[u]+=min(H,L);
    f[u]+=min(H,L);
    g[u]+=min(H,L);
    h[u]+=max(H,L)-min(H,L);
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