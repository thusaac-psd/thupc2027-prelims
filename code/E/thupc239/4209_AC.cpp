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
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    if (!(n & 1)) {
        rep (l, 1, n / 2)
            cout << l << ' ' << n / 2 + l - 1 << endl;
        string res;
        cin >> res;
        res = " " + res;
        
        if (n == 2) {
            if (res[1] == '1')
                cout << 1 << endl;
            else
                cout << 2 << endl;
        } else {
            int p = 0;
            rep (l, 1, n / 2 - 1) {
                if (res[l] == '0' && res[l + 1] == '1')
                    p = n / 2 + l;
                else if (res[l] == '1' && res[l + 1] == '0')
                    p = l;
            }
            if (!p) {
                if (res[1] == '0')
                    p = n;
                else
                    p = n / 2;
            }
            cout << p << endl;
        }
    } else {
        rep (l, 1, n / 2)
            cout << l << ' ' << n / 2 + l - 1 << endl;
        cout << n << ' ' << n << endl;
        string res;
        cin >> res;
        res = " " + res;

        if (n == 3) {
            if (res[1] == '1')
                cout << 1 << endl;
            else if (res[2] == '1')
                cout << 3 << endl;
            else
                cout << 2 << endl;
        } else {
            int p = 0;
            rep (l, 1, n / 2 - 1) {
                if (res[l] == '0' && res[l + 1] == '1')
                    p = n / 2 + l;
                else if (res[l] == '1' && res[l + 1] == '0')
                    p = l;
            }
            if (!p) {
                if (res[1] == '1')
                    p = n / 2;
                else if (res[m] == '1')
                    p = n;
                else
                    p = n - 1;
            }
            cout << p << endl;
        }
    }



    return 0;
}