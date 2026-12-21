#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
void solve(){
    int n;
    long long k;
    cin>>n>>k;
    vector<vector<int> > ad(n);
    for(int i=1,u,v;i<n;i++)
    {
        cin>>u>>v;
        u--;v--;
        ad[u].push_back(v);
        ad[v].push_back(u);
    }
    vector<long long> a(n);
    for(auto &x :a) cin>>x;
    long long ans=n;
    if(k>0||(k%2!=0)){
        auto dfs=[&](auto&&self,int u,int p,int dp,int r) -> void{
            if(u>r&&abs(a[u]-a[r])==dp+k) ans++;
            for(int v : ad[u]) if(v!=p) self(self,v,u,dp+1,r);
        };
        for(int r=0;r<n;r++) dfs(dfs,r,-1,0,r);
        cout<<ans%mod<<endl;
        return;
    }
    if(k==0){
        auto dfs=[&](auto&&self,int u,int p,int dp,int r) -> long long{
            long long s=0;
            //if(u>v&&abs(a[u]-a[r])==dp+k) ans++;
            for(int v : ad[u]) if(v!=p) s=(s+self(self,v,u,dp+1,r))%mod;
            return (u!=r&&a[u]==a[r]+dp)?(2*s+1)%mod:s;
        };
        for(int r=0;r<n;r++) ans=(ans+dfs(dfs,r,-1,0,r))%mod;
        cout<<ans<<endl;
        return;
    }
    long long d=-k/2;
    if(2*d>=n){
        cout<<n%mod<<endl;
        return;
    }
    vector<long long> inv(n+2,1);
    for(int i=2;i<=n+1;i++){
        inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    }
    vector<int> stk(n),cnt(n);
    auto dfs=[&](auto&&self,int u,int p,int dp,int r) -> long long{
        stk[dp]=u;
        if(dp>=2*d&&a[u]==a[r]+dp-2*d&&(dp>2*d||u>r))
        ++cnt[stk[dp-d+1]];
        long long pp=1,s=0;
        for(int v : ad[u]) if(v!=p){
            long long dv=self(self,v,u,dp+1,r);
            pp=pp*(cnt[v]+1)%mod;
            s=(s+dv*inv[cnt[v]+1])%mod;
            cnt[v]=0;
        }
        return (pp*(1+s)+mod-1)%mod;
    };
    for(int r=0;r<n;r++) ans=(ans+dfs(dfs,r,-1,0,r))%mod;
    cout<<ans<<endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}