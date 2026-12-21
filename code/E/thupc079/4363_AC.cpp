#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int s[N]; 
int main() {
    int n; cin >> n; int m = n + 1 >> 1;
    cout << m << '\n';
    for (int i = 1; i <= m; i++)
        cout << i + 1 << ' ' << min(m + i, n) << '\n';
    fflush(stdout);
    for (int i = 1; i <= m; i++) {
        char x; cin >> x; 
        int l = i + 1, r = min(m + i, n);
        if (x == '1') s[l]++, s[r + 1]--;
        else s[1]++, s[l]--, s[r + 1]++, s[n + 1]--;
    }
    for (int i = 1; i <= n; i++) s[i] += s[i - 1];
    bool fl = 0; 
    for (int i = 1; i <= n; i++)
        if (s[i] == m) {
            cout << i << '\n';
            if (fl) assert(0);
            fl = 1;
        }
    fflush(stdout); 
    return 0; 
}