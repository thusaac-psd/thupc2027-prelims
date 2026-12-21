#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
using ll=long long;
auto build_table(){
    auto calc=[](int s,int t){
        int x=s;
        for(int i=0;i<3;++i)
            if((s>>i)&1)
                for(int j=0;j<3;++j)
                    if((t>>j)&1){
                        if(abs(i+j-2)>1)return 0;
                        x|=(1<<(i+j-1));
                    }
        return x;
    };
    array<array<int,8>,8>comp{};
    for(int s=1;s<8;++s)
        for(int t=1;t<8;++t)
            comp[s][t]=calc(s,t);
    return comp;
}
const array<array<int,8>,8>comp=build_table();
ll dp[2000001][8];
ll a[2000001];
vector<int>edge[2000001];
constexpr ll inf=0x3f3f3f3f3f3f3f3f;
void dfs(int u,int fa){
    fill(dp[u],dp[u]+8,-inf);
    dp[u][1]=-a[u],dp[u][2]=0,dp[u][4]=a[u];
    for(const auto&v:edge[u]){
        if(v==fa)continue;
        dfs(v,u);
        copy(dp[u],dp[u]+8,dp[0]),fill(dp[u],dp[u]+8,-inf);
        for(int s=1;s<8;++s)
            for(int t=1;t<8;++t)
                dp[u][comp[s][t]]=max(dp[u][comp[s][t]],dp[0][s]+dp[v][t]);
    }
}
void work(){
    int n;
    cin>>n;
    for(int i=1;i<=n;++i)cin>>a[i],edge[i].clear();
    for(int _=n,u,v;--_;){
        cin>>u>>v;
        edge[u].push_back(v),edge[v].push_back(u);
    }
    dfs(1,0);
    ll res=-inf;
    for(int s=1;s<8;++s)res=max(res,dp[1][s]);
    cout<<res<<'\n';
}
void main(){
    int t;
    for(cin>>t;t--;work());
}
}
int main(){
    ios_base::sync_with_stdio(false),cin.tie(nullptr);
    Mortis::main();
    return 0;
}