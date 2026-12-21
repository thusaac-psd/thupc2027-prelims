#include <bits/stdc++.h>

using namespace std;

char p[50002];
int n, m;

int main() {
    scanf("%d", &n);
    printf("%d\n", m = (n + 1) / 2);
    for (int i = 1; i <= m; ++i) printf("%d %d\n", i, i + m - 1);
    fflush(stdout);
    scanf("%s", p + 1);
    int i = 1;
    while (p[i + 1] == p[1]) ++i;
    printf("%d\n", i + (p[1] == '0') * m);
    return 0;
}