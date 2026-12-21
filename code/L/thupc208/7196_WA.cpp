#include<bits/stdc++.h>
using namespace std ;
#define int long long
const int N = 2e5 + 10 , mod = 1e9 + 7 ;
int n , k , ans = 0 , ans2 = 0 , pw[N] , X , a[N] ;
vector<int> g[N] ;
void dfs(int u , int f = 0 , int d = 0 , int s = 1 ) {
    for(int v : g[u] ) if(v != f){
        if(a[v] - X == d + 1) (ans += pw[s - 1] ) %= mod ;
         dfs(v , u , d + 1 , s + ((a[v] - X) == d + 1) ) ;
    }
}
int sz[N] ;
void dfs2(int u , int f = 0 , int d = 0 ) {
    ans += (abs(a[u] - X) == d + k) ;
    sz[u] = (d * 2 == -k) && (!a[u]) ;
    for(int v : g[u] ) if(v != f) dfs2(v , u , d + 1) , sz[u] += sz[v] ;
}
void solve() {
    cin >> n >> k ; ans = 0 ; pw[0] = 1 ;
    for(int i= 1 ; i <= n ;i ++ ) g[i].clear() , pw[i] = pw[i - 1] * 2 % mod ;
    for(int i = 1 ; i < n ; i ++ ) {
        int u , v ; cin >> u >> v ;
        g[u].push_back(v) ; g[v].push_back(u) ;
    }
    for(int i = 1 ; i <= n ; i ++ ) cin >> a[i] ;
    if(!k) { ans = n ;
        for(int i = 1 ; i <= n ;i  ++ ) {
            X = a[i] ;
            dfs(i) ;
        } cout << ans << '\n' ;
    } else {
        ans2 = 0 ;
        for(int i = 1 ; i <= n ; i ++ ) {
            X = a[i] ; int val = 1 , s1 = 0 , s2 = 0 ;
            dfs2(i) ;
            for(int v : g[i] ) {
                val = val * (sz[v] + 1) % mod ;
                (s2 += sz[v] * s1 % mod ) %= mod ;
                (s1 += sz[v] ) %= mod ;
            } // cout << val << ' ' << s1 << ' ' << s2 << '\n' ;
            (ans2 += val - s1 - s2 + mod * 2 - 1 ) %= mod ;
        } ans /= 2;  // cout << ans << '\n' ;
        ans += ans2 + n ;
        ans %= mod ;
        cout << ans << '\n' ;
    }
   
} 
signed main() {
    ios::sync_with_stdio(0), cin.tie(0) , cout.tie(0) ;
    int T ; cin >> T ;
    while(T -- ) solve() ;
     return 0; 
}