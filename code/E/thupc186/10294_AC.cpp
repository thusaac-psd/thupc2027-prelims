#include <bits/stdc++.h>
using namespace std;
int n, m, l[100005], r[100005];
char s[100005];

int main() {
    scanf("%d", &n);
    m = (n + 1) / 2;
    printf("%d\n", m);
    fflush(stdout);
    if (m == 1) { l[1] = 1; r[1] = 1; }
    else {
        l[1] = 1; r[1] = 2;
        for (int i = 2; i <= m - 1; i++) {
            l[i] = 2 * i - 2;
            r[i] = 2 * i;
        }
        l[m] = 2 * m - 2;
        r[m] = 2 * m - 1;
    }
    for (int i = 1; i <= m; i++) printf("%d %d\n", l[i], r[i]);
    fflush(stdout);

    scanf("%s", s);
    int cnt = 0, first = 0;
    for (int i = 1; i <= m; i++)
        if (s[i - 1] == '1') { cnt++; if (!first) first = i; }

    int p;
    if (cnt == 0)      p = 2 * m;
    else if (cnt == 1) p = (first == 1) ? 1 : 2 * first - 1;
    else               p = 2 * first;

    printf("%d\n", p); fflush(stdout);
    return 0;
}