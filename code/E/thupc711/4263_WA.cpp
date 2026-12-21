#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int m = 0;
    int x = 1;
    while (x < n) {
        x *= 2;
        m++;
    }
    int l[20];
    int r[20];
    for (int i = 0; i < m; i++) {
        l[i] = n + 1;
        r[i] = 0;
    }
    for (int p = 0; p < n; p++) {
        int g = p ^ (p >> 1);
        for (int i = 0; i < m; i++) {
            if ((g & (1 << i)) != 0) {
                if (p + 1 < l[i]) {
                    l[i] = p + 1;
                }
                if (p + 1 > r[i]) {
                    r[i] = p + 1;
                }
            }
        }
    }
    cout << m << endl;
    for (int i = 0; i < m; i++) {
        cout << l[i] << ' ' << r[i] << endl;
    }
    char s[100005];
    cin >> s;
    for (int p = 0; p < n; p++) {
        int g = p ^ (p >> 1);
        int b = 1;
        for (int i = 0; i < m; i++) {
            int c = (g & (1 << i)) ? '1' : '0';
            if (s[i] != c) {
                b = 0;
            }
        }
        if (b) {
            cout << p + 1 << endl;
            break;
        }
    }
    return 0;
}