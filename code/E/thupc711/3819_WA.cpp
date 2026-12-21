#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    int m = 0;
    while (m * (m + 1) / 2 + 1 < n) {
        m++;
    }
    cout << m << '\n';
    vector<int> L(m + 1), R(m + 1);
    for (int i = 1; i <= m; i++) {
        L[i] = i;
        if (n <= 2 * m) {
            R[i] = min(n, i + m - 1);
        } else {
            R[i] = n - m + i;
        }
        cout << L[i] << " " << R[i] << '\n';
    }
    string s;
    cin >> s;
    for (int p = 1; p <= n; p++) {
        bool f = true;
        for (int i = 1; i <= m; i++) {
            bool in = (p >= L[i] && p <= R[i]);
            if (in != (s[i - 1] == '1')) {
                f = false;
                break;
            }
        }
        if (f) {
            cout << p << '\n';
            break;
        }
    } 
    return 0;
}