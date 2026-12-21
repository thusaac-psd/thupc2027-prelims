/**
 * @author : cyb1010
 * @date   : 2026-12-13 11:06:06
 * @file   : A.cpp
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
int __, _;
bool cnt[30];
string x, y;
void work() {
    cin >> x >> y;
    memset(cnt, 0, sizeof(cnt));
    for (auto i : x) cnt[i - 'a'] ^= 1;
    for (auto i : y) cnt[i - 'a'] ^= 1;
    for (int i = 0; i < 30; i++) {
        if (cnt[i]) return cout << "0", void();
    }
    cout << "1";
}
int main() {
    // fo("A");
    cin.tie(0)->sync_with_stdio(0);
    cin >> _;
    while (_--) work();
    return 0 ^ __ ^ 0;
}