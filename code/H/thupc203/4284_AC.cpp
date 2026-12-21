#include<bits/stdc++.h>
using namespace std;
int n;
vector<int>G[2001000];
#define ll long long
ll dp[2001000][2][2],w[2010000];
void ad(ll &x,ll y){if(x<y)x=y;}
ll g[4][4],g_[4][4];
void dfs(int x,int f){
    for(int v:G[x])if(v!=f)dfs(v,x);
    for(int i=0;i<=2;i++)for(int j=0;j<=2;j++)g[i][j]=g_[i][j]=-1e18;
    g[0][0]=0;
    for(int v:G[x])if(v!=f){
        for(int i=0;i<=2;i++)for(int j=0;j<=2;j++)g_[i][j]=-1e18;
        for(int a=0;a<=2;a++)for(int b=0;b<=2;b++)
        for(int i=0;i<2;i++)for(int j=0;j<2;j++){
            int a_=a+i,b_=b+j;
            if(a_<=2&&b_<=2)ad(g_[a_][b_],g[a][b]+dp[v][i][j]);
        }
        for(int i=0;i<=2;i++)for(int j=0;j<=2;j++)g[i][j]=g_[i][j];
    }
    for(int i=0;i<2;i++)for(int j=0;j<2;j++)dp[x][i][j]=-1e18;
    for(int i=0;i<=2;i++)for(int j=0;j<=2;j++)for(int o=-1;o<=1;o++){
        int i_=max(0,i-o),j_=max(0,j+o);
        if(i_<=1&&j_<=1)ad(dp[x][i_][j_],g[i][j]+w[x]*o);
    }
}
void sol(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++)scanf("%lld",&w[i]),G[i].clear();
    for(int i=1,u,v;i<n;i++)
        scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
    dfs(1,0);
    ll ans=-1e18;
    for(int i=0;i<2;i++)for(int j=0;j<2;j++)
        ad(ans,dp[1][i][j]);
    printf("%lld\n",ans);
}
int main(){
    int T;cin>>T;while(T--)sol();
    return 0;
}