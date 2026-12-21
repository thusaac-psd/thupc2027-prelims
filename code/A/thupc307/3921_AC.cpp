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
    std :: string s ;
    std :: string t ;
    std :: cin >> s ;
    std :: cin >> t ;


    auto GetMask = [&] (std :: string s) -> int {
        int resa = 0 ;
        for (auto c : s) {
            resa ^= (1 << (c - 'a')) ;
        }    
        return resa ; 
    } ;

    int ma = GetMask (s) , mb = GetMask (t) ;
    if (ma == mb) {
        std :: cout << 1 ; 
    }
    else {
        std :: cout << 0 ; 
    }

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