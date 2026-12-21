#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
using db = double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int len = n / 2;
    vector<array<int, 2>> q;
    for (int i = 2; i + len - 1 <= n; ++i) {
        q.push_back({i, i + len - 1});
    }
    int m = q.size();
    cout << m << '\n';
    for (auto it : q) cout << it[0] << ' ' << it[1] << endl;
    string a;
    cin >> a;
    if (a.find('1') == string::npos) {
        cout << 1 << endl;
        return 0;
    }
    if (a[0] == '1') {
        for (int i = m - 1; i >= 0; --i) {
            if (a[i] == '1') {
                cout << 2 + i << endl;
                return 0;
            }
        }
    }
    for (int i = 0; i < m; ++i) {
        if (a[i] == '1') {
            cout << len + 1 + i << endl;
            return 0;
        }
    }
}