#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;
void solve(){
    int n;
    cin>>n;
    vector<int> a(n + 1);
    for(int i=1;i<=n;++i)cin>>a[i];
    vector<vector<int>> g(n + 1);
    for(int i=0;i<n-1;++i){
        int u,v;
        cin>>u>>v;g[u].push_back(v),g[v].push_back(u);
    }
    ll ans{};
    auto dfs = [&](auto&&dfs,int u,int p) -> pii {
        vector<ll> pos;
        vector<ll> neg;
        for(auto v:g[u])if(v!=p){
            auto [x,y] = dfs(dfs,v,u);
            // cout<<v<<" "<<x<<" "<<y<<"\n";
            pos.push_back(x);
            neg.push_back(y);
        }
        sort(pos.begin(),pos.end(),greater<>());
        sort(neg.begin(),neg.end(),greater<>());
        if(pos.size() == 0){
            if(a[u] >= 0)return {0,a[u]};
            return {-a[u],0};
        }
        ll cur = a[u];
        ll p1{},n1{};
        if(neg.size() > 1){
            cur += pos[1],p1 += pos[1];
            cur -= neg[1],n1 += neg[1];
            pos[0] -= pos[1];
            neg[0] -= neg[1];
        }
        if(cur >= 0){
            n1 += cur;
            neg[0] = max(0ll,neg[0] - cur);
        }else if(cur < 0){
            p1 += -cur;
            pos[0] = max(0ll,pos[0] - (-cur));
        }
        
        // cout<<u<<" ! "<<pos[0]<<" "<<neg[0]<<" : ";
        ans += (pos[0] + neg[0]);
        // cout<<ans<<"\n";
        return {p1,n1};
        

    };
    auto [x,y] = dfs(dfs,1,1);
    ans += x + y;
    
    cout<<ans<<"\n";
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int t;cin>>t;while(t--)
    solve();
}