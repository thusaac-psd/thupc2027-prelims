#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int m = (n + 1) / 2;  
    cout << m << '\n';
    for (int i = 1; i <= m - 1; ++i) {
        cout << i + 1 << ' ' << m + i << '\n';
    }
    cout << m + 1 << ' ' << n << '\n';
    cout.flush();
    string A;
    cin >> A;
    int p;
    if (A.find('1') == string::npos) {
        p = 1;
    } else if (A[0] == '1') {
        int cnt = 0;
        while (cnt < m && A[cnt] == '1') ++cnt;
        p = cnt + 1;
    } else {
        int cnt = 0;
        for (char c : A) {
            if (c == '1') ++cnt;
        }
        p = 2 * m - cnt + 1;
    }
    cout << p << '\n';
    cout.flush();
    return 0;
}