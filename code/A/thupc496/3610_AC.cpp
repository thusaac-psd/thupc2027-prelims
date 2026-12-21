#include<bits/stdc++.h>
#define int long long
#define mod 998244353ll
using namespace std;

int T;
int cnt[26];
char a[1000010];
char b[1000010];
char ans[100010];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> T;
    int now = -1;
    while (T--) {
        now++;
        cin >> a >> b;
        int la = strlen(a), lb = strlen(b);
        for (int i = 0; i < 26; i++) cnt[i] = 0;
        for (int i = 0; i < la; i++) cnt[a[i] - 'a']++;
        for (int i = 0; i < lb; i++) cnt[b[i] - 'a']--;
        bool flg = 1;
        for (int i = 0; i < 26; i++) {
            if (cnt[i] < 0) cnt[i] = -cnt[i];
            if (cnt[i] & 1) {
                flg = 0;
                break;
            }
        }
        if (flg) ans[now] = '1';
        else ans[now] = '0';
        for (int i = 0; i < la; i++) a[i] = 0;
        for (int i = 0; i < lb; i++) b[i] = 0;
    }
    cout << ans;

    return 0;
}
