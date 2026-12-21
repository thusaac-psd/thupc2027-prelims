#include <bits/stdc++.h>
#include <cassert>
#define int long long
using namespace std;
const int mod = 998244353; // 1000000007
const int inf = 4000000000000000000LL;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    vector<pair<int, int>> ps1(4), ps2(4);
    for (int i = 1; i <= 3; i++) {
        cin >> ps1[i].first >> ps1[i].second;
    }
    for (int i = 1; i <= 3; i++) {
        cin >> ps2[i].first >> ps2[i].second;
    }
    vector<pair<int, int>> es1(4), es2(4);
    es1[1] = {ps1[1].first - ps1[2].first, ps1[1].second - ps1[2].second};
    es1[2] = {ps1[2].first - ps1[3].first, ps1[2].second - ps1[3].second};
    es1[3] = {ps1[3].first - ps1[1].first, ps1[3].second - ps1[1].second};
    sort(es1.begin() + 1, es1.end());
    es2[1] = {ps2[1].first - ps2[2].first, ps2[1].second - ps2[2].second};
    es2[2] = {ps2[2].first - ps2[3].first, ps2[2].second - ps2[3].second};
    es2[3] = {ps2[3].first - ps2[1].first, ps2[3].second - ps2[1].second};
    sort(es2.begin() + 1, es2.end());
    if (es1 != es2) {
        cout << "No" << "\n";
        return;
    }
    vector<pair<int, int>> det(4), val(4);
    det[1] = {ps2[1].first - ps1[1].first, ps2[1].second - ps1[1].second};
    // det[2] = {ps2[2].first - ps1[2].first, ps2[2].second - ps1[2].second};
    // det[3] = {ps2[3].first - ps1[3].first, ps2[3].second - ps1[3].second};
    val[1] = {2 * ps1[1].first - ps1[2].first - ps1[3].first, 2 * ps1[1].second - ps1[2].second - ps1[3].second};
    val[2] = {2 * ps1[2].first - ps1[1].first - ps1[3].first, 2 * ps1[2].second - ps1[1].second - ps1[3].second};
    // val[3] = {2 * ps1[3].first - ps1[1].first - ps1[2].first, 2 * ps1[3].second - ps1[1].second - ps1[2].second};
    auto cross = [&](pair<int, int> &a, pair<int, int> &b) {
        return __int128(a.first) * b.second - __int128(a.second) * b.first;
    };
    if (cross(det[1], val[2]) % cross(val[1], val[2]) == 0 && cross(val[1], det[1]) % cross(val[1], val[2]) == 0) {
        cout << "Yes" << "\n";
        return;
    }
    cout << "No" << "\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}

/*
//  __   __              _     _ __  __
//  \ \ / /_   _  _   _ | | __(_)\ \/ /
//   \ V /| | | || | | || |/ /| | \  /
//    | | | |_| || |_| ||   < | | /  \
//    |_|  \__,_| \__,_||_|\_\|_|/_/\_\
*/
