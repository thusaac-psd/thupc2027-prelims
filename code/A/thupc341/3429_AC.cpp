#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 10;
int n, m, cntA[30], cntB[30];
char a[N], b[N];

int main() {
    int T; scanf("%d", &T);
    while (T--) {
        scanf("%s", a + 1);
        scanf("%s", b + 1);
        n = strlen(a + 1);
        m = strlen(b + 1);
        for (int i = 1; i <= 26; i ++)
            cntA[i] = 0, cntB[i] = 0;
        for (int i = 1; i <= n; i ++)
            cntA[a[i] - 'a' + 1] ++;
        for (int i = 1; i <= m; i ++)
            cntB[b[i] - 'a' + 1] ++;
        int ans = 1;
        for (int i = 1; i <= 26; i ++) {
            if (abs(cntA[i] - cntB[i]) % 2 != 0) {
                ans = 0;
            }
        }
        printf("%d", ans);
    }
    return 0;
}