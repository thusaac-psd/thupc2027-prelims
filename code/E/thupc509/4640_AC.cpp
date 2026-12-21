#include<bits/stdc++.h>
#define fi first
#define se second
#define MULT_TEST 0
using namespace std;
typedef long double ldb;
typedef unsigned long long ull;
const int INF = 0x3f3f3f3f;
const int MOD = 998244353;
const int N = 100005;
int A[N];
inline int read() {
    int w = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        w = (w << 1) + (w << 3) + ch - 48;
        ch = getchar();
    }
    return w * f;
}
inline void Solve() {
    int n;
    n = read(); n--;
    int m = n / 2 + 1, len = (n + 1) / 2;
    printf("%d\n", m);
    for (int i = 1; i <= m; i++) printf("%d %d\n", i, i + len - 1);
    fflush(stdout);
    string s;
    cin >> s;
    fflush(stdout);
    for (int i = 1; i <= m; i++) A[i] = s[i - 1] - '0';
    int ans = -1;
    for (int i = 1; i <= m; i++) {
        if (A[i] != A[1]) {
            if (A[i] == 1) ans = i + len - 1;
            else ans = i - 1;
            break;
        }
    }
    if (ans == -1) {
        if (A[1] == 1) ans = len;
        else ans = n + 1;
    }
    printf("%d\n", ans);
}
signed main() {
    int _ = 1;
#if MULT_TEST
    _ = read();
#endif 
    while (_--) Solve();
    return 0;
}