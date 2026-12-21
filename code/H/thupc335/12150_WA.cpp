#include<bits/stdc++.h>
using namespace std;
int T,n;
long long a[2000010];
long long dp[2000010][2];
long long ans;
vector<int>G[2000010];
void dfs(int x,int rt){
    dp[x][0]=dp[x][1]=0;
    for(int y:G[x])
        if(y!=rt){
            dfs(y,x);
            dp[x][0]=max(dp[x][0],dp[y][0]);
            dp[x][1]=max(dp[x][1],dp[y][1]);
        }
    long long cur=a[x]+dp[x][0]-dp[x][1];
    long long del=a[rt]-cur;
    if(del>0)dp[x][0]+=del;
    else dp[x][1]-=del;
    long long t=min(dp[x][0],dp[x][1]);
    ans+=t;dp[x][0]-=t;dp[x][1]-=t;
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);ans=0;
        for(int i=1;i<=n;++i){
            scanf("%lld",&a[i]);
            G[i].clear();
        }
        for(int i=1,u,v;i<n;++i){
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);printf("%lld\n",ans+dp[1][0]+dp[1][1]);
    }
}