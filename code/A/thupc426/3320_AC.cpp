#include <bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;
int t, n, m, cnt[26];
char a[N], b[N];
void check() {
    for(int i = 0; i < 26; i++) {
        cnt[i] = abs(cnt[i]);
        if(cnt[i] & 1) {
            printf("0");
            return ;
        }
    }
    printf("1");
}
signed main() {
    scanf("%d", &t);
    while(t--) {
        scanf("%s%s", a + 1, b + 1);
        n = strlen(a + 1), m = strlen(b + 1);
        for(int i = 0; i < 26; i++) cnt[i] = 0;
        for(int i = 1; i <= n; i++) cnt[a[i] - 'a']++;
        for(int i = 1; i <= m; i++) cnt[b[i] - 'a']--;
        check();
        
    }
}