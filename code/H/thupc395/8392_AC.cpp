#include<bits/stdc++.h>
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define per(i,l,r) for(int i=l;i>=r;i--)
#define pb push_back
#define ull unsigned long long
using namespace std;
const int N=2e6+5;
int t;
int n;
int a[N];
int f[N];
int dp[N][6];
vector<int>p{0};
vector<int>g[N];
void dfs(int u){
    p.pb(u);
    for(int &v:g[u]){
        if(v==f[u])continue;
        f[v]=u;
        dfs(v);
    }
    return ;
}
int calc(int F){
    rep(i,1,n){
        rep(j,0,5){
            dp[i][j]=-1e18;
        }
    }
    per(i,n,1){
        int u=p[i];
        int k0=0;
        int k1=-1e18;
        int k2=-1e18;
        int k3=-1e18;
        int k4=-1e18;
        int k5=-1e18;
        for(int &v:g[u]){
            if(u!=f[v])continue;
            int A=max(dp[v][0],dp[v][1]);
            int B=dp[v][2];
            int C=dp[v][3];
            int D=max(dp[v][4],dp[v][5]);
            int n0=k0+B;
            int n1=max(k1+B,k0+D);
            int n2=max(k2+B,k1+D);
            int n3=max(k3+B,k0+A);
            int n4=max(max(k4+B,k1+A),max(k3+D,k0+C));
            int n5=max(k5+B,k3+A);
            k0=n0;
            k1=n1;
            k2=n2;
            k3=n3;
            k4=n4;k5=n5;
        }
        int w=F*a[u];
        dp[u][0]=k0-w;
        dp[u][1]=max(k1-w,k3);
        dp[u][2]=k0;
        dp[u][3]=max(max(k2-w,k4),k5+w);
        dp[u][4]=max(k1,k3+w);
        dp[u][5]=k0+w;
    }
    int res=-1e18;
    rep(j,0,5)res=max(res,dp[1][j]);
    return res;
}
void solve(){
    rep(i,1,n)g[i].clear();
    cin>>n;
    rep(i,1,n)cin>>a[i];
    rep(i,2,n){
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(1);
    cout<<max(calc(1),calc(-1))<<"\n";
    p.clear();
    p.pb(0);
    return ;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--)solve();
    return 0;
}