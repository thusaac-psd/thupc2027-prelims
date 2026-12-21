#include <bits/stdc++.h>
const int N = 1 << 20;
int n, m, a[N];
int L[N], R[N];

int main()
{
    scanf("%d", &n);
    if (n & 1) {
        printf("%d\n", n + 1 >> 1);
        int B = n >> 1; m = n + 1 >> 1;
        for (int i = 1; i <= m; ++i) {
            printf("%d %d\n", i, i + B - 1), L[i] = i, R[i] = i + B - 1;
        }
        fflush(stdout);
        int sum = 0;
        for (int i = 1; i <= m; ++i)
            scanf("%1d", a + i), sum += a[i];
        if (!sum) { printf("%d", n); return 0; }
        if (!a[1]) {
            for (int i = 1; i <= m; ++i)
                if (a[i]) {
                    printf("%d", i + B - 1);
                    break;
                }
        } else {
            for (int i = m; i >= 1; --i) {
                if (a[i]) {
                    printf("%d", i);
                    break;
                }
            }
        } fflush(stdout);
    } else {
        printf("%d\n", n / 2 + 1);
        int B = n >> 1; m = n / 2;
        for (int i = 1; i <= m; ++i)
            L[i] = i, R[i] = i + B - 1, printf("%d %d\n", L[i], R[i]);
        fflush(stdout); int sum = 0;
        for (int i = 1; i <= m; ++i)
            scanf("%1d", a + i), sum += a[i];
        if (!sum) { printf("%d", n); return 0; }
        if (!a[1]) {
            for (int i = 1; i <= m; ++i)
                if (a[i]) {
                    printf("%d", i + B - 1);
                    break;
                }
        } else {
            for (int i = m; i >= 1; --i) {
                if (a[i]) {
                    printf("%d", i);
                    break;
                }
            }
        } fflush(stdout);
    }
    return 0;
}