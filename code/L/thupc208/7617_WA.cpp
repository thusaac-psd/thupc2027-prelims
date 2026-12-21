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
int ls[N] , b[N] ;
vector<int> V[N];
vector<int> C[N] ; 
void dfs2(int u , int f , int d , int c ) {
    ans += (abs(a[u] - X) == d + k) ;
    if(d * 2 == - k ) V[c].push_back(b[u] ) ; 
    for(int v : g[u] ) if(v != f) dfs2(v , u , d + 1 , c) ;
}
int T[N] ;
void solve() {
    cin >> n >> k ; ans = 0 ; pw[0] = 1 ;
    for(int i= 1 ; i <= n ;i ++ ) g[i].clear() , pw[i] = pw[i - 1] * 2 % mod ;
    for(int i = 1 ; i < n ; i ++ ) {
        int u , v ; cin >> u >> v ;
        g[u].push_back(v) ; g[v].push_back(u) ;
    }
    for(int i = 1 ; i <= n ; i ++ ) cin >> a[i] , ls[i] = a[i] ;
    sort(ls + 1, ls + 1 + n ) ;
    int cnt = unique(ls + 1, ls + 1 + n ) - ls - 1 ;
    for(int i = 1 ; i <= n ; i ++ ) b[i] = lower_bound(ls + 1,ls + 1 + cnt , a[i]) - ls ; // cout << b[i] << ' ' ;
    if(!k) { ans = n ;
        for(int i = 1 ; i <= n ;i  ++ ) {
            X = a[i] ;
            dfs(i) ;
        } cout << ans << '\n' ;
    } else {
        ans2 = 0 ;
        for(int i = 1 ; i <= n ; i ++ ) {
            X = a[i] ; 
            for(int i = 1 ; i <= cnt ; i ++ ) C[i].clear() ;
            for(int v : g[i] ) {
                V[v].clear() ;
                dfs2(v , i , 1 , v) ;
                for(int x : V[v] ) {
                    if(T[x]) C[x].pop_back() ;
                    T[x] ++ ;
                    C[x].push_back(T[x]) ;
                }
                for(int x : V[v] ) {
                    T[x] -- ;
                }
            } // cout << val << ' ' << s1 << ' ' << s2 << '\n' ;
            for(int i = 1 ; i <= n ; i ++ ) if(C[i].size() > 2){
                int val = 1 , s1 = 0 , s2 = 0 ;
                for(int z : C[i] ) {
                    val = val * (z + 1) % mod ;
                    (s2 += z * s1 % mod ) %= mod ;
                    (s1 += z) %= mod ;
                }
                (ans2 += val - s1 - s2 + mod * 2 - 1 ) %= mod ;
            }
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