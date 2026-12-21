#include<bits/stdc++.h>
using namespace std;
#ifdef _WIN32
    #define getchar _getchar_nolock
#else
    #define getchar getchar_unlocked
#endif
inline int read() {
    int x=0,f=1;char chr=getchar();
    while (chr<'0'||'9'<chr){if(chr=='-')f=-f;chr=getchar();}
    while ('0'<=chr&&chr<='9'){x=x*10+chr-'0';chr=getchar();}
    return x*f;
}
const int N = 2e6 + 10;
int T;
char a[N],b[N];
int cnt[26];
bool solve() {
    cin >> (a + 1) >> (b + 1);
    int n = strlen(a + 1),m = strlen(b + 1);
    memset(cnt,0,sizeof(cnt));
    for (int i = 1; i <= n; i++) {
        cnt[a[i] - 'a']++;
    }
    for (int i = 1; i <= m; i++) {
        cnt[b[i] - 'a']--;
    }
    for (int i = 0; i < 26; i++) {
        if (cnt[i] & 1) return false;
    }
    return true;
}
int main() {
    T = read();
    while (T--) {
        cout << solve();
    }
    return 0;
}