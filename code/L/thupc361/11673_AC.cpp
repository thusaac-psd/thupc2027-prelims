#include<bits/stdc++.h>
using namespace std;
constexpr int M=2005,mod=1e9+7;
int n,k,a[M],u[M],v[M],id[M],pw[M],rk[M],dep[M],cnt1[M],cnt2[M],fath[M];//dis[M][M];
vector<int>adj[M];
int rdc(int x){return x>=mod?x-mod:x;}
void solve(){
    cin>>n>>k;
    for (int i=1;i<=n;i++) adj[i].clear();
    for (int i=pw[0]=1;i<=n;i++) pw[i]=rdc(pw[i-1]<<1);
    for (int i=1;i<n;i++){
        cin>>u[i]>>v[i];
        adj[u[i]].emplace_back(v[i]);
        adj[v[i]].emplace_back(u[i]);
    }
    for (int i=1;i<=n;i++) cin>>a[i];
    for (int i=pw[0]=1;i<=n;i++) pw[i]=rdc(pw[i-1]<<1);
    iota(id+1,id+n+1,1);
    sort(id+1,id+n+1,[&](int x,int y){return a[x]<a[y];});
    int ans=0;
    for (int i=1;i<=n;i++) rk[id[i]]=i;
    // for (int i=1;i<=n;i++) cerr<<id[i]<<", ";cerr<<'\n';
    for (int i=1;i<=n;i++){
        vector<int>ord;
        for (int j=1;j<=n;j++) cnt1[j]=cnt2[j]=0;
        auto dfs=[&](auto self,auto x,auto f,auto d) -> void {
            ord.emplace_back(x);
            if (k<=0&&k%2==0&&((-k)/2)<ord.size())
                fath[x]=ord[ord.size()-((-k)/2)-1+(k<0)];
            else fath[x]=-1;
            dep[x]=d; for (auto y:adj[x]) if (y!=f) self(self,y,x,d+1);
            ord.pop_back();
        };
        dfs(dfs,i,0,0);ans++;
        for (int j=1;j<=n;j++){
            if (rk[j]<=rk[i]) continue;
            if (a[j]-a[i]!=dep[j]+k) continue;
            if (fath[j]==-1) ans++;
            else cnt1[fath[j]]++;
            // if (i==9) cerr<<"   "<<j<<":"<<fath[j]<<"!\n";
        }   
        auto getans=[&](auto self,auto x,auto f) -> int {
            int prod=1,sum=0;
            for(auto v:adj[x])
            if(v!=f)
            {
                int res=self(self,v,x);
                int mv=1+(k!=0?cnt1[v]:0);
                sum=(1ll*sum*mv+1ll*prod*res)%mod;
                prod=1ll*prod*mv%mod;
            }
            if(k==0)return (1ll*(prod+sum)*pw[cnt1[x]]-1)%mod;
            else return (prod+sum-1)%mod;
        };
        ans=(ans+getans(getans,i,0))%mod;
        // cerr<<i<<":"<<ans<<"!\n";
    }
    if(ans<0)ans+=mod;
    cout<<ans<<'\n';
    return;
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T;cin>>T;while (T--) solve();return 0;
}
