#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000000
int dp[N],a[N],n,ans;
vector<int>e[N];
void dfs(int u,int fa){
    int o=0,p=0;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        if(dp[v]>0)o=max(o,dp[v]);
        else p=max(p,-dp[v]);
    }
    if(a[u]>0){
        if(a[u]>o){
            dp[u]=a[u];
            ans+=p; 
        }else{
            dp[u]=o;
            ans+=o-a[u]; 
            ans+=p;
        }
    }else if(a[u]<0){
        if(-a[u]>p){
            dp[u]=a[u];
            ans+=o;
        }else{
            dp[u]=-p;
            ans+=p-(-a[u]);
            ans+=o;
        }
    }else{ 
        if(o>p){
            dp[u]=o;
            ans+=p+o;
        }else if(p>o){
            dp[u]=-p;
            ans+=o+p;
        }else{
            dp[u]=0;
            ans+=o+p;
        }
    }
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;++i)cin>>a[i],e[i].clear(),dp[i]=0;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    ans+=abs(dp[1]);
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}