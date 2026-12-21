#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using vec = vector<ll>;
using arr = array<ll, 2>;
const int mod = 1000000000 + 7;
const int N = 500000 + 7;
const ll inf = (1LL << 62) - 1;

#ifdef LOCAL
struct CerrColor {
    CerrColor()  { std::cerr << "\033[91m"; }
    ~CerrColor() { std::cerr << "\033[0m"; }
};
#define cerr (CerrColor{}, std::cerr)
#else
#define cerr if constexpr (true) {} else std::cerr
#endif


using pr = array<ll, 2>;

pr sub(pr a, pr b){
    return {a[0] - b[0], a[1] - b[1]};
}

bool divide(ll a, ll b, ll &res){
    if(b == 0 || a % b )return 1;
    res = a / b;
    return 0;

}

// bool same(pr a, pr b){
//     return a == b;
// }

void solve(){
    vector<array<ll, 2>>a(3), b(3);
    for(int i = 0; i < 6; ++ i){
        if(i < 3)cin >> a[i][0] >> a[i][1];
        else cin >> b[i - 3][0] >> b[i - 3][1];
    }

    auto check = [&](){
        int d = -1;
        // cerr << 123 << endl;
        vector<array<ll, 2>>delta(3);
        for(int shift = 0; shift < 3; ++ shift){
            for(int i = 0; i < 3; ++ i){
                int j = (i + shift) % 3;
                delta[i] = sub(b[j], a[i]);
                cerr << delta[i][0] << ' ' << delta[i][1] << ' ' << "shift = " << shift << endl;
            }
            if(delta[0] == delta[1] && delta[1] == delta[2]){
                d = shift;
                break;
            }
        }
        if(d == -1){
            return false;
        }
        cerr << "passed same\n" << "d = " <<d << '\n';
        auto [dx, dy] = delta[0];
        auto [e1, e2] = sub(a[1], a[0]);
        auto [p1, p2] = sub(a[2], a[0]);
        ll A, B;
        if(divide(e2 * dx - e1 * dy, p1 * e2 - p2 * e1, B))return false;
        if(divide(p2 * dx - p1 * dy, p2 * e1 - p1 * e2, A))return false;
        if(((A + B * 2) % 3 + 3) % 3 == d)return true;
        cerr << "found A, B " << A << ' ' << B << endl;
        return false;
    };
    cerr << "first\n";
    if(check())cout << "yes\n";
    else{
        cerr << "second\n";
        a[2] = {a[0][0] + a[1][0] - a[2][0], 
                a[0][1] + a[1][1] - a[2][1]};
        if(check())cout << "YES\n";
        else cout << "NO\n";
    }

}

int main(){

#ifdef LOCAL
    auto f = freopen("input.txt", "r", stdin);
#else
    cin.tie(0);
    ios::sync_with_stdio(false);
#endif
    int T;
    cin >> T;
    while(T --){
        solve();
    }
    return 0;

}