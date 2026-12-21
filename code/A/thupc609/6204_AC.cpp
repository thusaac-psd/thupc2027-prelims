#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

void solve() {
    string a;
    cin >> a;

    string b;
    cin >> b;

    vector<int> v(26);
    for (auto i : a) { v[i - 'a']++; }
    for (auto i : b) { v[i - 'a']--; }

    int ans = 1;
    for (auto i : v) if (i % 2 != 0) { ans = 0; }

    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t--) { solve(); }
}
