#include<bits/stdc++.h>
using namespace std ;
#define int long long
const int N = 2000 + 10 , mod = 1e9 + 7 ;
int n , k , ans = 0 , ans2 = 0 , pw[N] , X , a[N] ;
vector<int> g[N] ;
void dfs(int u , int f = 0 , int d = 0 , int s = 1 ) {
    for(int v : g[u] ) if(v != f){
        if(a[v] - X == d + 1) (ans += pw[s - 1] ) %= mod ;
         dfs(v , u , d + 1 , s + ((a[v] - X) == d + 1) ) ;
    }
}
int ls[N] , b[N] ;
vector<int> V[N] , V2[N] , V3[N] ;
vector<pair<int , int>> C[N] , C1[N] , C2[N]; 
int to[N][N][2] ; 
void dfs2(int u , int f , int d , int c ) {
    ans += (abs(a[u] - X) == d + k) ;
    if(d * 2 == - k ) V[c].push_back(b[u] ) ; 
    if(k % 2 == 0 ) {
        if(a[u] - d - k / 2 - k < a[u] && to[u][d][1]) {
            // if(ls[to[u][d][1]] == 18) {cout << a[u] - d + (k / 2) << ' ' << u << '\n' ;}
            V2[c].push_back(to[u][d][1]);
        }
        if(a[u] + d + k / 2 + k > a[u] && to[u][d][0]) {
            // if(ls[to[u][d][0]] == 18) {cout << u << '\n' ;}
            V3[c].push_back(to[u][d][0]) ;
        }
    }
    for(int v : g[u] ) if(v != f) dfs2(v , u , d + 1 , c) ;
}
int T[N] ;
bool in[N] ;
int A[N][3] , inv[N] ;
int Pow(int x ,int n ) {
    if(n == 0) return 1 ;
    int a =Pow(x , n / 2 ) ;
    return a * a % mod * (n & 1? x : 1 ) % mod ;
}
void solve() {
    cin >> n >> k ; ans = 0 ; pw[0] = 1 ; inv[0] = 1 ;
    for(int i= 1 ; i <= n + 1;i ++ ) g[i].clear() , pw[i] = pw[i - 1] * 2 % mod , inv[i] = Pow(i , mod -2) ;
    for(int i = 1 ; i < n ; i ++ ) {
        int u , v ; cin >> u >> v ;
        g[u].push_back(v) ; g[v].push_back(u) ;
    }
    for(int i = 1 ; i <= n ; i ++ ) cin >> a[i] , ls[i] = a[i] ;
    sort(ls + 1, ls + 1 + n ) ;
    int cnt = unique(ls + 1, ls + 1 + n ) - ls - 1 ;
    for(int i = 1 ; i <= n ; i ++ ) b[i] = lower_bound(ls + 1,ls + 1 + cnt , a[i]) - ls ; // cout << b[i] << ' ' ;
    for(int i = 1 ; i <= n ; i ++ ) {
        {
         // 
         int now = a[i] + k + k / 2 + 1 ;
         int g = lower_bound(ls + 1, ls + 1 + cnt , now ) - ls ;
         for(int j = 1 ; j <= n ; j ++ ) {
            if(g > cnt) break ; 
            if(now == ls[g] ) {to[i][j][0] = g ; ++ g ; }
            else to[i][j][0] = 0 ; now ++ ;
         }
        }
        {
        
         int now = a[i] - k - k / 2 - n ;
         int g = lower_bound(ls + 1, ls + 1 + cnt , now ) - ls ;
         for(int j = n ; j ; j -- ) {
            if(g > cnt) break ; 
            if(now == ls[g] ) {to[i][j][1] = g ; ++ g ; }
            else to[i][j][1] = 0 ; now ++ ;
         }
        }
    }
    if(!k) { ans = n ;
        for(int i = 1 ; i <= n ;i  ++ ) {
            X = a[i] ;
            dfs(i) ;
        } cout << ans << '\n' ;
    } else {
        ans2 = 0 ;
        for(int i = 1 ; i <= n ; i ++ ) {
            X = a[i] ; 
            for(int i = 1 ; i <= cnt ; i ++ ) C[i].clear() , C2[i].clear() , C1[i].clear();
            for(int v : g[i] ) {
                V[v].clear() ; V2[v].clear() , V3[v].clear() ;
                dfs2(v , i , 1 , v) ;
                for(int x : V[v] ) {
                    if(T[x]) C[x].pop_back() ;
                    T[x] ++ ;
                    C[x].push_back({T[x] , v}) ;
                }
                for(int x : V[v] ) {
                    T[x] -- ;
                }
                for(int x : V2[v] ) {
                    // cout << x<< ' ' ;
                    if(T[x]) C1[x].pop_back() ;
                    T[x] ++ ;
                    C1[x].push_back({T[x] , v}) ;
                } //cout << '\n' ;
                for(int x : V2[v] ) {
                    T[x] -- ;
                }
                for(int x : V3[v] ) {
                    if(T[x]) C2[x].pop_back() ;
                    T[x] ++ ;
                    C2[x].push_back({T[x] , v}) ;
                }
                for(int x : V3[v] ) {
                    T[x] -- ;
                }
            } // cout << val << ' ' << s1 << ' ' << s2 << '\n' ;
            for(int i = 1 ; i <= cnt ; i ++ ) {
                vector<int> bh ;
                for(auto [z , id] : C[i] ) if(!in[id]) bh.push_back(id) , in[id] = 1 ;
                for(auto [z , id] : C1[i] ) if(!in[id]) bh.push_back(id) , in[id] = 1;
                for(auto [z , id] : C2[i] ) if(!in[id]) bh.push_back(id) , in[id] = 1 ;
                for(int x : bh) in[x] = 0 ;
                for(auto [z , id] : C[i] ) {
                    A[id][0] = z ;
                }
                for(auto [z , id] : C1[i] ) {
                    // cout << z << ' ' << id << '\n';
                    A[id][1] = z ;
                }
                for(auto [z , id] : C2[i] ) {
                    A[id][2] = z ;
                }
                int val = 1 , s1 = 0 , s2 = 0 , pr1 , pr2 ;
                for(int x : bh) {
                    val = val * (A[x][0] + 1) % mod ;
                    (s2 += A[x][0] * s1 % mod ) %= mod ; (s1 += A[x][0] ) %= mod ;
                } (ans2 += val - s1 - s2 - 1 + mod * 2) %= mod ;
                pr1 = pr2 = 0 ;
                // cout << ans2 << '\n' ;
                int pr3 = 0 , pr4 = 0 ;
                for(int x : bh) {
                    // cout << x << ' ' << A[x][0] << ' ' << A[x][1] << ' ' << A[x][2] << '\n' ;
                    assert(A[x][0] <= n) ;
                    (ans2 += (A[x][1] + A[x][2]) * val % mod * inv[A[x][0] + 1] % mod ) %= mod; 
                    // cout << ans2 << '\n' ;
                    (ans2 += mod - (A[x][1] + A[x][2]) * (s1 - A[x][0] + mod + 1) % mod ) %= mod ;
                    // cout << ans2 << '\n' ;
                    (ans2 += pr1 * A[x][2] % mod * val % mod * inv[A[x][0] + 1] % mod ) %= mod ;
                    (ans2 += pr2 * A[x][1] % mod * val % mod * inv[A[x][0] + 1] % mod ) %= mod ;
                    (ans2 += mod - pr3 * A[x][2] % mod ) %= mod ;
                    (ans2 += mod - pr4 * A[x][1] % mod ) %= mod ;
                    (pr1 += A[x][1] * inv[A[x][0] + 1] % mod ) %= mod ;
                    (pr2 += A[x][2] * inv[A[x][0] + 1] % mod ) %= mod ;
                    (pr3 += A[x][1]) %= mod ;
                    (pr4 += A[x][2]) %= mod ;
                }// cout << ls[i] << "&" << ans2 << '\n' ; 
                // if(ans2) exit(0) ;
                for(int x : bh) for(int o = 0; o < 3 ; o ++ ) A[x][o] = 0; 
            }// cout << i << ' ' << ans2 << '\n' ; exit(0) ;
        } ans /= 2;// cout << ans + n << '\n' ;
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