#include <bits/stdc++.h>
#define Size(x) int(x.size())
#define All(x) x.begin(),x.end()
#define dout std :: cerr << "[DEBUG] "
#define rep(i,x,y) for(auto i(x);i<=(y);++i)
#define rrep(i,x,y) for(auto i(x);i>=(y);--i)
#define Debug(x) dout << #x << " = " << x << '\n'

using ll = long long ;
using ull = unsigned long long ;

void Main () {
    int n , m ; 
    std :: cin >> n ;
    m = 2 * n + 2; 
    std :: vector <ll> a (m + 1) ; 
    std :: vector <ll> d (m + 1) ;
    std :: vector <ll> pos (m + 1) , neg (m + 1) ;
    std :: vector < std :: vector <int> > g (m + 1) ;
    std :: vector <int> fa (m + 1) ;
    rep (i,1,n) {
        std :: cin >> a[i] ; 
        g[i].emplace_back (n + i) ;
        g[n + i].emplace_back (i) ;
    }
    int u , v ;
    rep (i,1,n - 1) {
        std :: cin >> u >> v ;
        g[u].emplace_back (v) ;
        g[v].emplace_back (u) ;
    }
    g[0].emplace_back (1) ;
    g[1].emplace_back (0) ;
    ll ans = 0 ;
    auto dfs1 = [&] (int u,int f,auto self) -> void {
        fa[u] = f ; 
        d[u] = a[u] - a[f] ;
        for (auto v : g[u]) {
            if (v == f) 
                continue; 
            self (v , u , self) ;
            ans = std :: max (ans , neg[u] + pos[v] + std :: max (d[v] , 0ll)) ;
            // std :: cerr << u << ' ' << v << ' ' << pos[u] << ' ' << neg[u] << '\n' ;
            ans = std :: max (ans , pos[u] + neg[v] + std :: max (-d[v] , 0ll));
            pos[u] = std :: max (pos[u] , pos[v] + std :: max (d[v] , 0ll)) ;
            neg[u] = std :: max (neg[u] , neg[v] + std :: max (-d[v] , 0ll)); 
        }   
    } ; 
    dfs1 (0 , -1 , dfs1) ;
    std :: cout << ans << '\n' ; 
}

signed main () {
    std :: ios :: sync_with_stdio (false) ;
    std :: cin.tie (0) ;
    std :: cout.tie (0) ;
    int T = 1 ;
    std :: cin >> T ;
    while (T --)
        Main ( ) ;
}