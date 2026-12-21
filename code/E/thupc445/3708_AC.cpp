/**
 * @author : cyb1010
 * @date   : 2026-12-13 11:12:28
 * @file   : E.cpp
 */
#include <bits/stdc++.h>
using namespace std;
#define fo(s) freopen(s ".in", "r", stdin), freopen(s ".out", "w", stdout)
#define fi first
#define se second
#define ALL(v) (v).begin(), (v).end()
#define SZ(v) int(v.size())
typedef double db;
typedef long double ldb;
typedef long long ll;
typedef unsigned long long ull;
void ckmx(int &x, int y) { x < y && (x = y); }
void ckmn(int &x, int y) { x > y && (x = y); }
int __, n, m;
string s;
int main() {
    // fo("E");
    cin.tie(0)->sync_with_stdio(0);
    cin >> n, m = (n + 1) >> 1;
    cout << m << '\n';
    for (int i = 1; i <= m; i++) cout << i << ' ' << i + m - 1 << '\n';
    cout << endl;
    cin >> s, s.push_back('0');
    if (!(n & 1) && count(ALL(s), '1') == 0) return cout << n << '\n', 0;
    if (s[0] == '0') {
        int p = 0;
        while (s[p] == '0') p++;
        cout << p + m << '\n';
        return 0;
    }
    int p = 0;
    while (s[p] == '1') p++;
    cout << p << '\n';
    return 0 ^ __ ^ 0;
}