#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef long long ll;
const int N = 1e6 + 5;
int a[N], n, m;
vector<pair<int, int> > ans;
int b[N];
int main() {
    //cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    cin >> n;
    ans.clear();
    int l = (n + 1) / 2, r = l + 1;
    if (l < n) ans.push_back(mp(l + 1, n));
    while (l != 1) {
        ans.push_back(mp(l, r));
        l--, r++;
    }
    cout << ans.size() << '\n';
    for (auto i : ans) cout << i.x << ' ' << i.y << '\n';
    fflush(stdout);
    string s;
    cin >> s;
    int m = s.size();
    int L = 0, R = n + 1;
    pair<int, int> seg = mp(1, n);
    For(i, 0, m - 1) {
        if (s[i] == '1') {
            seg.x = max(seg.x, ans[i].x);
            seg.y = min(seg.y, ans[i].y);
        } else {
            b[ans[i].x] += 1;
            b[ans[i].y + 1] -= 1;
        }
    }
    For(i, 1, n) b[i] += b[i - 1];
    For(i, seg.x, seg.y) {
        if (b[i]) continue;
        cout << i;
    }
    fflush(stdout);
    return 0;
}