#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int m = (n + 1) / 2; 


    cout << m << "\n";
    for (int i = 1; i <= m; ++i) {
        int l = i;
        int r = min(i + m - 1, n);
        cout << l << " " << r << "\n";
    }
    cout.flush();

    string s;
    cin >> s;

    int cnt1 = 0;
    for (char c : s) if (c == '1') ++cnt1;

    int pos;
    if (cnt1 == 0) {

        pos = 2 * m;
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