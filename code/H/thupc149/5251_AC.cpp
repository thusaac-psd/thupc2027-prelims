#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
int t;
int n;
vector<int>G[N];
long long a[N];
long long dp[N][3];
long long ans;
void dfs(int now,int fa){
    dp[now][0]=0;
    dp[now][1]=a[now];
    dp[now][2]=-a[now];
    
    for(int x:G[now]){
        if(x==fa)   continue;
        dfs(x,now);
        dp[now][1]=max(dp[now][1],a[now]+dp[x][2]);
        dp[now][2]=max(dp[now][2],-a[now]+dp[x][1]);
        dp[now][1]=max(dp[now][1],dp[x][1]);
        dp[now][2]=max(dp[now][2],dp[x][2]);
    }
    ans=max(ans,dp[now][1]);
    ans=max(ans,dp[now][2]);
    long long max1=LONG_LONG_MIN,max2=LONG_LONG_MIN;
    int id1=0,id2=0;
    int tot=0;
    for(int x:G[now]){
        if(x==fa)   continue;
        tot++;
        if(dp[x][1]>max1){
            max1=dp[x][1];
            id1=x;
        }
        if(dp[x][2]>max2){
            max2=dp[x][2];
            id2=x;
        }
    }
    if(tot<2)   return;
    if(id1!=id2 && max1!=LONG_LONG_MIN && max2!=LONG_LONG_MIN){
        ans=max(ans,max1+max2);
    }
    long long max11=LONG_LONG_MIN,max12=LONG_LONG_MIN;
    for(int x:G[now]){
        if(x==fa)   continue;
        if(x==id1)  continue;
        max11=max(max11,dp[x][1]);
    }
    for(int x:G[now]){
        if(x==fa)   continue;
        if(x==id2)  continue;
        max12=max(max12,dp[x][2]);
    }
    if(id1==id2){
        ans=max(ans,max1+max12);
        ans=max(ans,max2+max11);
    }
    ans=max(ans,max1+max11-a[now]);
    ans=max(ans,max2+max12+a[now]);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        cout<<ans<<"\n";
        for(int i=1;i<=n;i++){
            G[i].clear();
            dp[i][0]=dp[i][1]=dp[i][2]=0;
        }
    }
    return 0;
}