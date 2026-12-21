#include <bits/stdc++.h>
using namespace std;
#define int long long

int ct1[100], ct2[100];
char s[1000010], t[1000010];

void solve() {
    scanf("%s%s", s + 1, t + 1);
    for(int i = 0; i <= 26; i++) ct1[i] =  ct2[i] = 0;
    int lns = strlen(s + 1), lnt = strlen(t + 1);
    for(int i = 1; i <= lns; i++) ct1[s[i] - 'a']++;
    for(int i = 1; i <= lnt; i++) ct2[t[i] - 'a']++;
    for(int i = 0; i < 26; i++) {
        if(ct1[i] % 2 != ct2[i] % 2) return printf("0"), void();
    }
    printf("1");
}

signed main() {
    int t; scanf("%lld", &t);
    while(t--) solve();
}