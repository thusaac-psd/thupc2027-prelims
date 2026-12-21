// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
// #define int ll
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

constexpr int mod = 1000000007;
ll qpow(ll b, ll e) {
    b %= mod, e %= mod - 1;
    ll r = 1;
    while (e) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod, e >>= 1;
    }
    return r;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;

        vector<int> recS(26, 0), recT(26, 0);

        auto rec = [&](string &s, vector<int> &rec) {
            for (int i = 0; i < s.length(); ++i)
                ++rec[s[i] - 'a'];
        };

        rec(s, recS);
        rec(t, recT);

        bool valid = 1;
        rep (i, 0, 25)
            valid &= ((recS[i] & 1) == (recT[i] & 1));

        cout << valid;
    }
    cout << "\n";

    return 0;
}