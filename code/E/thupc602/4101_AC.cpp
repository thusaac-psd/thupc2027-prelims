#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1; i <= m; i++) {
        cout << i << " " << i + m - 1 << endl;
    }
    string s;
    cin >> s;
    int cnt = count(s.begin(), s.end(), '1');
    if (s[0] == '1') {
        cout << cnt << endl;
    }
    else {
        cout << 2 * m - cnt << endl;
    }
    return 0;
}