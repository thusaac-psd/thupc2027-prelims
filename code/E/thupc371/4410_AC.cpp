#include <bits/stdc++.h>
#define LL long long
using namespace std;
const int NR = 1e5 + 5;

int n, m;

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    cin >> n;
    m = n + 1 >> 1;
    if (n & 1) ++n;
    cout << m << endl;
    for (int i = 1; i <= m; i++)
        cout << i << ' ' << i + m - 1 << endl;
    string s; cin >> s;
    if (s[0] == '0' && s[m - 1] == '0') cout << n << endl;
    else {
        int fst = 0, lst = 0;
        for (int i = 0; i < m; i++)
            if (s[i] == '1') {fst = i; break;}
        for (int i = m - 1; i >= 0; i--)
            if (s[i] == '1') {lst = i; break;}
        if (fst == 0) cout << lst + 1 << endl;
        else cout << m + fst << endl;
    }
    cerr << (double)clock() / CLOCKS_PER_SEC << endl;
    return 0;
}