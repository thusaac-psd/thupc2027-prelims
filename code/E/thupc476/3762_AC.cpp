#include <bits/stdc++.h>
#define rep(i,j,k) for (int i = (j); i <= (k); i ++)
using namespace std;
int n, m;
string s;
int main () {
    ios::sync_with_stdio (0);
    cin.tie (0);
    cin >> n;
    m = (n + 1) / 2;
    cout << m << '\n';
    rep (i, 1, m) cout << i << ' ' << i + m - 1 << '\n';
    cout.flush ();
    cin >> s;
    int L = -1, R = -1;
    rep (i, 0, m - 1) {
        if (s[i] == '1') {
            if (L == - 1) L = i + 1;
            R = i + 1;
        }
    }
    int p;
    if (L == - 1) p = 2 * m;
    else if (L == 1) p = R;
    else p = L + m - 1;
    cout << p << '\n';
    cout.flush ();
    return 0;
}