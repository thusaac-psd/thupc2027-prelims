#include <bits/stdc++.h>

using namespace std;

const int N = 1e6 + 5, M = 26;

int n, m;
char s[N], t[N];
int c[M];
char ans[N];

inline int Solve() {
    scanf("%s%s", s, t);
    n = strlen(s), m = strlen(t);
    memset(c, 0, sizeof c);
    for (int i = 0; i < n; i ++ ) {
       c[s[i] - 'a'] ^= 1; 
    }
    for (int i = 0; i < m; i ++ ) {
       c[t[i] - 'a'] ^= 1; 
    }
    int ans = 1;
    for (int i = 0; i < M; i ++ ) ans &= c[i] == 0;
    return ans;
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