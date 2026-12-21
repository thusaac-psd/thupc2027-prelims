#include <bits/stdc++.h>

using std::cin, std::cout;
using std::string;

int main() {
    int n;
    cin >> n;

    int m = (n + 1) / 2;
    cout << m << '\n';
    for (int l = 1; l <= m; l++) {
        cout << l << ' ' << (l + m - 1) << '\n';
    }
    cout.flush();

    string p;
    cin >> p;

    int r;
    if (p[0] == '0') {
        int k = 0;
        while (k < m && p[k] == '0') {
            k++;
        }
        r = k + m;
    } else {
        int k = 0;
        while (k < m && p[k] == '1') {
            k++;
        }
        r = k;
    }
    cout << r << '\n';
    cout.flush();

    return 0;
}
