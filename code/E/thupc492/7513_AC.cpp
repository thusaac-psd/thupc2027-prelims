#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << '\n';
    for (int i = 1; i <= m; ++i) {
        int l = i;
        int r = i + m - 1;
        cout << l << ' ' << r << '\n';
    }
    cout.flush();
    string A;
    cin >> A;
    int c = 0;
    for (char ch : A) {
        if (ch == '1') ++c;
    }
    int p;
    if (c == 0) {
        p = 2 * m;
    } else if (A[0] == '1') {
        p = c;
    } else {
        p = 2 * m - c;
    }
    cout << p << '\n';
    cout.flush();
    return 0;
}