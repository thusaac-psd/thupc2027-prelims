#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int n, m, l[N], r[N], c[N], c2[N];
char s[N];

int main() {
    scanf("%d", &n);
    m = (n + 1) / 2;
    printf("%d\n", m);
    for (int i = 1; i <= m; i++)
        l[i] = i, r[i] = n - m + i - 1;
    for (int i = 1; i <= m; i++)
        printf("%d %d\n", l[i], r[i]);
    
    fflush(stdout);

    scanf("%s", s + 1);

    int L = 0, R = 0, cnt = 0;
    for (int i = 1; i <= m; i++) {
        if (s[i] == '0') c[l[i]]++, c[r[i] + 1]--;
        else c2[l[i]]++, c2[r[i] + 1]--, cnt++;
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        c[i] += c[i - 1];
        c2[i] += c2[i - 1];
        if (cnt == c2[i] && !c[i])
            ans = i;
    }
    printf("%d\n", ans);
    fflush(stdout);

    return 0;
}