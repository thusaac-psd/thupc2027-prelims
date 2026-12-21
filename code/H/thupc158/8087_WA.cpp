#include <bits/stdc++.h>
#define int long long
using namespace std;
int T,n,dp[2000086][4],va[2000068];
//0,1,2,3->含根+，不含根+，含根-，不含根-
vector<int> a[2000086]; 
void dfs(int x,int fa)
{
    int mxp=0,nmxp=0,mxm=0,nmxm=0,pp=0,mm=0;
    for(auto f:a[x])
    {
        if(f==fa) continue;
        dfs(f,x);
        if(dp[f][0]>mxp) nmxp=mxp,mxp=dp[f][0];
        else if(dp[f][0]>nmxp) nmxp=dp[f][0];
        if(dp[f][2]>mxm) nmxm=mxm,mxm=dp[f][2];
        else if(dp[f][2]>nmxm) nmxm=dp[f][2];
        pp+=dp[f][1],mm+=dp[f][3];
    }
    int ppp=mxp-nmxp,mmm=mxm-nmxm;
    va[x]+=nmxp-nmxm;
    dp[x][0]+=nmxp,dp[x][2]+=nmxm,dp[x][1]+=pp,dp[x][3]+=mm;
    if(va[x]<0) dp[x][0]+=-va[x],dp[x][3]+=mmm,dp[x][1]+=max(0ll,ppp+va[x]);
    else dp[x][2]+=va[x],dp[x][1]+=ppp,dp[x][3]+=max(0ll,mmm-va[x]);
    //cout<<dp[x][0]<<' '<<dp[x][1]<<' '<<dp[x][2]<<' '<<dp[x][3]<<' ';
    return;
}
signed main()
{
    ios::sync_with_stdio(false); 
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++) cin>>va[i];
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        dfs(1,0);
        cout<<dp[1][0]+dp[1][1]+dp[1][2]+dp[1][3]<<'\n';
        for(int i=1;i<=n;i++) dp[i][0]=dp[i][1]=dp[i][2]=dp[i][3]=0,a[i].clear();
    }
    return 0;
}