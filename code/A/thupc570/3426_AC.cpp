//#undef YJL
#include <bits/stdc++.h>
//#include <atcoder/all>

#ifdef YJL

#include <algo/debug.h>

#else
#define debug(...)0
#define debugN(...)0
#endif
using namespace std;
using i64 = long long;

array<int, 26> get() {
    string s;
    cin >> s;
    array<int, 26> freq = {};
    for (auto &e: s) {
        freq[e - 'a'] ^= 1;
    }
    return freq;
}

void solve() {
    auto f1 = get();
    auto f2 = get();
    cout << (f1 == f2);
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
#ifdef YJLFILE
    freopen("1.in", "r", stdin);
#endif
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
