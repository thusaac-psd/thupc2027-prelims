#include <bits/stdc++.h>
using namespace std;

template <typename T> inline bool ckmx(T &x, T y){return (x < y) ? (x = y, 1) : 0;}
template <typename T> inline bool ckmn(T &x, T y){return (x > y) ? (x = y, 1) : 0;}
typedef long long ll;

// const int N = ;

ll x[4], y[4], u[4], v[4];

bool trans(ll &u, ll &v){
    ll ou = u, ov = v;
    __int128 k = x[2] * y[3] - x[3] * y[2];
    __int128 b = ou * y[3] - ov * x[3];
    if(b % k) return 0;
    u = b / k;
    b = ov - (__int128)u * y[2];
    if(y[3]){
        if(b % y[3]) return 0;
        v = b / y[3];
    }else{
        if(b) return 0;
        b = ou - (__int128) u * x[2];
        if(b % x[3]) return 0;
        v = b / x[3];
    }
    assert(u * x[2] + v * x[3] == ou);
    assert(u * y[2] + v * y[3] == ov);
    return 1;
}

bool solve(){
    cin >> x[1] >> y[1] >> x[2] >> y[2] >> x[3] >> y[3];
    cin >> u[1] >> v[1] >> u[2] >> v[2] >> u[3] >> v[3];
    x[2] -= x[1], x[3] -= x[1], u[1] -= x[1], u[2] -= x[1], u[3] -= x[1];
    y[2] -= y[1], y[3] -= y[1], v[1] -= y[1], v[2] -= y[1], v[3] -= y[1];
    if(!trans(u[1], v[1])) return 0;
    if(!trans(u[2], v[2])) return 0;
    if(!trans(u[3], v[3])) return 0;

    if((u[1] - v[1]) % 3 != 0) return 0;
    bool up = u[3] == u[1] && v[3] == v[1] + 1;
    bool left = u[3] == u[1] - 1 && v[3] == v[1];
    bool rd = u[3] == u[1] + 1 && v[3] == v[1] - 1;
    if(u[2] == u[1] && v[2] == v[1] - 1){//down
        return rd || left;
    }else if(u[2] == u[1] + 1 && v[2] == v[1]){//right
        return rd || up;
    }else if(u[2] == u[1] - 1 && v[2] == v[1] + 1){//lu
        return left || up;
    }else return 0;
}

int main(){
    cin.tie(nullptr) -> sync_with_stdio(0);
    int T = 1;
    cin >> T;
    while(T--){
        cout << (solve() ? "Yes" : "No") << '\n';
    }
    return 0;
}