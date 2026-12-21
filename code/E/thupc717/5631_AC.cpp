#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int m = (n + 1) / 2;
    printf("%d\n", m);
    for (int j = 1; j <= m; ++j) {
        int L = j + 1;
        int R = j + m;
        if (R > n) R = n;
        printf("%d %d\n", L, R);
    }
    fflush(stdout);
    static char a[100005];
    if (scanf("%s", a) != 1) return 0;
    int lo = 0, hi = 0;
    for (int j = 1; j <= m; ++j) {
        if (a[j - 1] == '1') {
            if (!lo) lo = j;
            hi = j;
        }
    }
    int p;
    if (!lo) p = 1;
    else if (hi < m) p = hi + 1;
    else p = lo + m;
    printf("%d\n", p);
    fflush(stdout);
    return 0;
}
