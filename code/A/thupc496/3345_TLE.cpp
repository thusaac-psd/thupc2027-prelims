#include<bits/stdc++.h>
#define int long long
#define mod 998244353ll
using namespace std;

int T;
int cnt[2][26];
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
        for (int i = 0; i < 26; i++) cnt[0][i] = cnt[1][i] = 0;
        for (int i = 0; i < strlen(a); i++) cnt[0][a[i] - 'a']++;
        for (int i = 0; i < strlen(b); i++) cnt[0][b[i] - 'a']--;
        bool flg = 1;
        for (int i = 0; i < 26; i++) {
            if (cnt[0][i] < 0) cnt[0][i] = -cnt[0][i];
            if (cnt[0][i] & 1) {
                flg = 0;
                break;
            }
        }
        if (flg) ans[now] = '1';
        else ans[now] = '0';
    }
    cout << ans;

    return 0;
}
