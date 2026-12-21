#include <bits/stdc++.h>
using namespace std;


void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = i ^ (i >> 1);
    vector<tuple<int, int, int>> o;
    for (int j = 0; j < 30; ++j) for (int i = 0; i < n; ++i) if (a[i] >> j & 1)
    {
        int k = i;
        while (k + 1 < n && (a[k + 1] >> j & 1)) ++k;
        o.push_back({i, k, j});
        i = k;
    }
    
    cout << o.size() << '\n';
    for (auto [l, r, id] : o) cout << l + 1 << " " << r + 1 << '\n';
    cout.flush();
    string s;
    cin >> s;
    int v = 0;
    for (int i = 0; i < o.size(); ++i) if (s[i] == '1')
        v |= (1 << get<2>(o[i]));
    for (int i = 0; i < n; ++i) if (a[i] == v) cout << i + 1 << '\n';
    cout.flush();
}

int main()
{
    ios::sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(15);
    int T = 1;
    // cin >> T;
    while (T--) solve();
}
