#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 5;
int n;
int a[maxn];
char s[maxn];
int main() {
    scanf("%d", &n);
    int m = (n + 1) >> 1;
    printf("%d\n", m);
    fflush(stdout);
    for(int i = 1; i <= m; i ++) {
        printf("%d %d\n", i, min(n, i + m));
        fflush(stdout);
    }
    scanf("%s", s + 1);
    for(int i = 1; i <= m; i ++) {
        if(s[i] == '0') {
            a[i] ++;
            a[min(n, i + m) + 1] --;
        }
    }
    for(int i = 2; i <= n; i ++) a[i] += a[i - 1];
    int ans = 0;
    for(int i = n; i >= 1; i --) {
        if(!a[i]) {
            ans = i;
            break;
        }
    }
    printf("%d\n", ans);
    return 0;
}
