#include<bits/stdc++.h>
using namespace std;
const int N=2e6+6;
int n,a[N],x,y;
long long dp[N][4];
vector<int>tr[N];
void dfs(int x,int f){
    for(int y:tr[x]){
        if(y==f)continue;
        dfs(y,x);
        dp[x][0]=max(dp[x][0],dp[y][0]);
        dp[x][1]=max(dp[x][1],dp[y][1]);
    }
    if(a[x]<0)dp[x][0]-=a[x];
    else dp[x][1]+=a[x];
    dp[x][2]=dp[x][0]+dp[x][1];
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int _=1;
    cin>>_;
    while(_--){
        cin>>n;
        for(int i=1;i<=n;i++){
            tr[i].clear();
            memset(dp[i],0,sizeof dp[i]);
        }
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<n;i++){
            cin>>x>>y;
            tr[x].push_back(y);
            tr[y].push_back(x);
        }
        dfs(1,1);
        cout<<dp[1][2]<<'\n';
    }
    return 0;
}