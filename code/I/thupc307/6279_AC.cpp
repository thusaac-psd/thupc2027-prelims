#include <bits/stdc++.h>
#define Size(x) int(x.size())
#define All(x) x.begin(),x.end()
#define dout std :: cerr << "[DEBUG] "
#define rep(i,x,y) for(auto i(x);i<=(y);++i)
#define rrep(i,x,y) for(auto i(x);i>=(y);--i)
#define Debug(x) dout << #x << " = " << x << '\n'

using ll = long long ;
using ull = unsigned long long ;
using i128 = __int128_t ; 
using u128 = __uint128_t ;

struct node {
    ll x , y ;
    node (ll x = 0 ,ll y = 0) : x(x), y(y) {}
    node neg () {
        return node (-x , -y) ;
    }
    bool operator==(node n1) {
        return x==n1.x && y==n1.y;
    }
} ; 
node operator+(node a,node b) {
    return node (a.x + b.x , a.y + b.y) ; 
}
ll cross (node a,node b) {
    return a.x * b.y - a.y * b.x ;
}


ull mul_mod(ull a, ull b, ull m) { return u128(a) * b % m; }
ull pow_mod(ull a, ull b, ull m) {
    ull ans = 1 % m;
    for (; b; b >>= 1, a = mul_mod(a, a, m))
        if (b & 1)
            ans = mul_mod(ans, a, m);
    return ans;
}
i128 exgcd(i128 a, i128 b, i128 &x, i128 &y) {
    if (!b) {
        x = 1;
        y = 0;
        return a;
    }
    i128 g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
ll inverse(ll a, ll m) {
    i128 x, y;
    i128 g = exgcd((i128(a) % m + m) % m, m, x, y);
    if (g != 1)
        return -1;
    return (x % m + m) % m;
}


void Main () {
    node a , b , c ;
    std :: cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y ;
    node ta , tb , tc ;
    std :: cin >> ta.x >> ta.y >> tb.x >> tb.y >> tc.x >> tc.y ; 
    node v1 = b + a.neg () ;
    node v2 = c + a.neg () ;
    node tar = ta + a.neg () ;
    ll det = cross (v1 , v2) ;
    ll c1 = cross (tar , v2) ;
    ll c2 = cross (v1 , tar) ;
    if (c1 % det || c2 % det) {
        std :: cout << "No\n" ;
        return ;
    }
    ll arg1 = c1 / det , arg2 = c2 / det ; 
    ll xh = arg1 - arg2 ;
    if (xh % 3) {
        std :: cout << "No\n" ;
        return ; 
    }

    node f1 = tb + ta.neg () ; 
    node f2 = tc + ta.neg () ;

    std :: vector < std :: pair < node , node > > reach = {
        std :: make_pair (v1 , v2) , 
        std :: make_pair (v1 , v1 + v2.neg()) , 
        std :: make_pair (v2.neg() , v1 + v2.neg ()) , 
        std :: make_pair (v2.neg() , v1.neg()) ,
        std :: make_pair (v2 + v1.neg(), v1.neg()) , 
        std :: make_pair (v2 + v1.neg() , v2) 
    } ;
    
    for (auto r : reach) {
        if (r.first == f1 && r.second == f2) {
            std :: cout << "Yes\n" ; 
            return ;
        }
    }
    std :: cout << "No\n" ;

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