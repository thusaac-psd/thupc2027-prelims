#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

int n, m;

int main() {
    cin >> n, m = (n + 1) >> 1;
    cout << m << endl;
    for (int i = 1; i <= m; i++) cout << i << ' ' << i + m - 1 << endl;
    string s; cin >> s;
    int l = 1, r = n;
    for (int i = 1; i <= m; i++) {
        int L = i, R = i + m - 1;
        if (s[i - 1] == '1') l = max(l, L), r = min(r, R);
        else if (L <= l && l <= R) l = max(l, R + 1);
        else if (L <= r && r <= R) r = min(r, L - 1);
    }
    cout << l << endl;
    return 0;
}