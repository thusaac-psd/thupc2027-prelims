#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
int cnt[26];
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        For(i, 0, 25) cnt[i] = 0;
        for (auto i : s) cnt[i - 'a']++;
        for (auto i : t) cnt[i - 'a']--;
        bool f = 1;
        For(i, 0, 25) {
            if (abs(cnt[i]) & 1) {
                f = 0;
                break;
            }
        }
        if (f) cout << 1;
        else cout << 0;
    }
    return 0;
}