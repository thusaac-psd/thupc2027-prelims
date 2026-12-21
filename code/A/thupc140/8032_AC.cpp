#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e6 + 5;
char s[maxn], t[maxn];
int n, m;
int cs[26], ct[26];
void Sol() {
    scanf("%s%s", s + 1, t + 1);
    n = (int)strlen(s + 1);
    m = (int)strlen(t + 1);
    memset(cs, 0, sizeof(cs));
    memset(ct, 0, sizeof(ct));
    for(int i = 1; i <= n; i ++) {
        cs[s[i] - 'a'] ^= 1;
    }
    for(int i = 1; i <= m; i ++) {
        ct[t[i] - 'a'] ^= 1;
    }
    bool ok = true;
    for(int i = 0; i < 26 && ok; i ++) {
        if(cs[i] ^ ct[i]) ok = false;
    }
    printf("%d", ok ? 1 : 0);
}
int main() {
    int T;
    scanf("%d", &T);
    while(T --) {
        Sol();
    }
    printf("\n");
    return 0;
}
