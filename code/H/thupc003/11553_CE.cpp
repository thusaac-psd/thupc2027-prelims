#include <bits/stdc++.h>
using i64 = long long ; 
const i64 INF =  1e18 ; 
void solve(){
    int n ; 
    std::cin >> n ;
    std::vector<i64>a(n + 1) ; 
    for(int i = 1; i <= n ; i++){
        std::cin >> a[i] ; 
    }
    std::vector<std::vector<int>>edges(n + 1) ; 
    for(int i = 1 ; i < n ; i++){
        int u , v ;
        std::cin >> u >> v ;
        edges[u].push_back(v) ; 
        edges[v].push_back(u) ; 
    }
    std::vector<i64>dp(n + 1) ;
    i64 ans = 0 ;  
    const auto dfs=[&](auto && self , int u , int fa)->void{
        for(const auto & y : edges[u]){
            if(y == fa)continue ; 
            self(self , y , u) ; 
        }
        int op1 = (a[u] >= 0);  
        i64 MI = dp[u] ; 
        for(const auto & y : edges[u]){
            if(y == fa)continue ; 
            int op2 = (a[y] >= 0) ; 
            if(op1 != op2){.
                ans += std::abs(dp[y]) ; 
            }else{
                MI= std::min(MI , std::abs(dp[y])) ; 
            }
        }
        dp[u] = MI ; 
        ans += std::abs(a[u]) - MI ; 
    };
    dfs(dfs , 1 , 0 ) ; 
    std::cout << ans << '\n' ; 
}
int main(){
    int t = 1 ; 
    std::cin >> t ; 
    while(t--){
        solve() ; 
    }
 }