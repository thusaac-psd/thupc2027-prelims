#include<bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define irep(i, r, l) for (int i = r; i >= l; --i)
using namespace std;


const int N = 1e5 + 5;

pair <int, int> ans[N];
int c[N], cnt = 0;

int main () {
    #ifdef LOCAL
    freopen ("test.in", "r", stdin);
    freopen ("test.out", "w", stdout);
    #endif
    int n, m, lcur, rcur;
    string s;
    cin >> n, lcur = 1, rcur = n;
    rep (i, 1, (n + 1) / 2) {
        ans[++cnt].first = i, ans[cnt].second = i + (n + 1) / 2 - 1;
    }
    cout << cnt << endl;
    rep (i, 1, cnt) cout << ans[i].first << " " << ans[i].second << endl;
    cin >> s;
    rep (i, 1, cnt) {
        if (s[i - 1] == '1') {
            lcur = max (lcur, ans[i].first), rcur = min (rcur, ans[i].second);
        }
    }
    rep (i, 1, cnt) {
        if (s[i - 1] == '0') {
            ++c[ans[i].first], --c[ans[i].second + 1];
        }
    }
    rep (i, 1, n) {
        c[i] += c[i - 1];
    }
    rep (i, lcur, rcur) {
        if (c[i] == 0) {
            cout << i << endl;
            return 0;
        }
    }
    return 0;
}