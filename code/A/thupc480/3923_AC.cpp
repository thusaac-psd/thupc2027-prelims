#include <bits/stdc++.h>
#define all(x) x.begin (), x.end ()
#define x first
#define y second
using namespace std;
using ll = long long;
using db = double;
using u64 = unsigned long long;
const ll INF = ll (1e18) + 7;
const int inf = 1e9 + 7;

template <typename T>
inline void cmax (T &a, const T &b) {if (a < b) a = b;}
template <typename T>
inline void cmin (T &a, const T &b) {if (a > b) a = b;}

void init () {

}

void solve () {
    string a, b; cin >> a >> b;
    
    vector cnt (200, 0);
    for (auto v : a) cnt[v] ^= 1;
    for (auto v : b) cnt[v] ^= 1;

    if (a.size () % 2 != b.size () % 2 || *max_element (all(cnt))) cout << 0;
    else cout << 1;
}

int main () {
#ifndef ONLINE_JUDGE
    freopen ("1.in", "r", stdin);
    freopen ("my.out", "w", stdout);
#endif
    ios :: sync_with_stdio (0);
    cin.tie (0), cout.tie (0);

    init ();

    int c, t = 1;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve ();
    }

    return 0;
}