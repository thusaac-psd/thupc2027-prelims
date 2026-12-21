#include<bits/stdc++.h>
using namespace std;
using ll = long long;
ll a, b, c, d;
tuple<ll, ll, bool> resol(int al, int bt) {
    ll y1 = a * bt - c * al;
    ll x1 = b * bt - d * al;
    ll base = a * d - b * c; 
    if(y1 % abs(base) || x1 % abs(base)) return make_tuple(1ll, 1ll, 1);
    return make_tuple(-x1 / base, y1 / base, 0);
}
int line(ll x, ll y) {
    ll t = ((x + y) % 3 + 3) % 3;
    if(t == 0) {
        return ((-x) % 3 + 3) % 3;
    }
    if(t == 1) {
        return ((2-x) % 3 + 3) % 3;
    }
    if(t == 2) {
        return ((1-x) % 3 + 3) % 3;
    }
    exit(-1);
}
pair<ll, ll> p[3];
pair<ll, ll> q[3];
int T;
void solve() {
    for(int i = 0; i < 3; i++) cin >> p[i].first >> p[i].second;
    for(int i = 0; i < 3; i++) cin >> q[i].first >> q[i].second;
    a = p[1].first - p[0].first;
    b = p[1].second - p[0].second;
    c = p[2].first - p[0].first;
    d = p[2].second - p[0].second;
    for(int i = 0; i < 3; i++) q[i].first -= p[0].first, q[i].second -= p[0].second;
    for(int i = 0; i < 3; i++) {
        for(int j = i + 1; j < 3; j++) {
            if(q[i] == q[j]) {
                cout << "No\n";
                return ;
            }
        }
    }
    array<pair<ll, ll>, 3> t;
    ll xi = INT64_MAX, xx = INT64_MIN, yi = INT64_MAX, yx = INT64_MIN;
    for(int i = 0; i < 3; i++) {
        auto tmp = resol(q[i].first, q[i].second);
        if(get<2>(tmp)) {
            cout << "No\n";
            return;
        }
        t[i] = make_pair(get<0>(tmp), get<1>(tmp));
        xi = min(xi, get<0>(tmp));
        xx = max(xx, get<0>(tmp));
        yi = min(yi, get<1>(tmp));
        yx = max(yx, get<1>(tmp));
    }
    if(abs(xi - xx) <= 1 && abs(yi - yx) <= 1) {
        // for(int x = xi; x <= xx; x++) {
        //     for(int y = yi; y <= yx; y++) {
        //         bool exist = false;
        //         for(int i = 0; i < 3; i++) {
        //             if(t[i].first == x && t[i].second == y) {
        //                 exist = true;
        //                 break;
        //             }
        //         }
        //         if(!exist && (x & 1 != y & 1)) {
        //             cout << "No\n";
        //             return;
        //         }
        //     }
        // }
        // if(((t[0].first & 1) == (t[0].second & 1))
        // && ((t[1].first & 1) != (t[1].second & 1)) 
        // && (t[1].first & 1)
        // && ((t[2].first & 1) != (t[2].second & 1)) 
        // && (t[2].second & 1)
        // ) cout << "Yes\n";
        if(line(t[0].first, t[0].second) == 0
        &&line(t[1].first, t[1].second) == 1
        &&line(t[2].first, t[2].second) == 2
    )cout << "Yes\n";
        else cout << "No\n";
    }
    else cout << "No\n";
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while(T--) solve();
}

/*
1
0 0 2 0 0 2
0 0 0 2 2 0

1
0 0 2 0 0 2
2 2 4 2 2 4
*/