#include <bits/stdc++.h>

using namespace std;

const int N = 1e6 + 5;

int n, m;
char s[N], t[N];
int c[3];
char ans[N];

inline int Solve() {
    scanf("%s%s", s, t);
    n = strlen(s), m = strlen(t);
    c[0] = c[1] = c[2] = 0;
    for (int i = 0; i < n; i ++ ) {
       c[s[i] - 'a'] ^= 1; 
    }
    for (int i = 0; i < m; i ++ ) {
       c[t[i] - 'a'] ^= 1; 
    }
    return c[0] == 0 && c[1] == 0 && c[2] == 0;
}

int main() {
    int T;
    scanf("%d", &T);
    for (int i = 0; i < T; i ++ ) {
        ans[i] = '0' + Solve();
    }
    puts(ans);
    return 0;
}