#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 1) {
        cout << 1 << "\n";
        return 0;
    }

    int M = 1;
    while (M < n) M <<= 1;
    int m = M / 2;

    cout << m << "\n";
    for (int i = 1; i <= m; ++i) {
        int l = i;
        int r = min(m + i - 1, n);   // 裁剪，防止越界
        cout << l << " " << r << "\n";
    }
    cout.flush();

    string s;
    cin >> s;

    int cnt1 = 0;
    for (char c : s) if (c == '1') ++cnt1;

    int pos;
    if (cnt1 == 0) {
        pos = 2 * m;                 // 全 0
    } else if (s[0] == '1') {
        int L = 0;
        while (L < m && s[L] == '1') ++L;
        pos = L;
    } else {
        int L = 0;
        while (L < m && s[m - 1 - L] == '1') ++L;
        pos = 2 * m - L;
    }

    cout << pos << "\n";
    return 0;
}