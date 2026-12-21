#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define L(i, l, r) for (ll i = (l); i <= (r); i ++)
#define R(i, r, l) for (ll i = (r); i >= (l); i --)
namespace Sednorote {
    ll n;
    const ll N = 4e5 + 5;
    ll a[N], b[60 + 5][60 + 5], c[60 + 5][60 + 5], d1[60 + 5][60 + 5], d2[60 + 5][60 + 5];
    ll ac = 0, op[N], ans[N][3];
    vector<ll> s[60 + 5][60 + 5];
    void sol() {
        cin >> n;
        ll sm = 0;
        L(i, 1, n) cin >> a[i], sm += a[i];
        L(i, 0, 60) L(j, 0, 60) b[i][j] = c[i][j] = 0, d1[i][j] = d2[i][j] = 0, s[i][j].clear();
        L(i, 1, n) {
            if (sm % a[i] != 0) {
                cout << "No\n";
                return;
            }
            ll nw = sm / a[i];
            ll c1 = 0, c2 = 0;
            while (nw % 2 == 0) c1 ++, nw /= 2;
            while (nw % 3 == 0) c2 ++, nw /= 3;
            if (nw > 1) {
                cout << "No\n";
                return;
            }
            b[c1][c2] ++;
            s[c1][c2].push_back(i);
        }
        c[0][0] = 1;
        L(i, 0, 60) {
            ll nw = 0;
            R(j, 60, 0) {
                // if (i == 0 && j == 0) {
                //     cout << ((3 - nw) % 3) * 2 << "&&&\n";
                // }
                c[i + 1][j + 1] += ((3 - nw % 3)) * 2;
                d1[i][j + 1] += (3 - nw) % 3;
                // if (d1[i][j + 1] != 0) {
                    // cout << i << ' ' << j + 1 << "&&&\n";
                    // 
                // }
                nw = (nw + 2) / 3;
                d2[i][j] += nw;
                nw += b[i][j];
                if (nw <= c[i][j]) {
                    c[i + 1][j] += (c[i][j] - nw) * 2;
                    d1[i][j] += (c[i][j] - nw);
                    nw = 0;
                } else {
                    nw -= c[i][j];
                }
            }
            if (nw) {
                // cout << i << ' ' << c[1][1] << "***\n";
                // cout << i << "***\n";
                cout << "No\n";
                return;
            }
        }
        ac = 0;
        R(i, 60, 0) R(j, 60, 0) {
            ll len = s[i][j].size();
            if (i > 0) {
                ll v = d1[i - 1][j];
                // if (i == 1 && j == 1) {
                //     cout << v << "^^\n";
                // }
                while (v --) {
                    ac ++;
                    op[ac] = 2;
                    ans[ac][0] = s[i][j][len - 1];
                    s[i][j].pop_back();
                    len --;
                    ans[ac][1] = s[i][j][len - 1];
                    s[i][j].pop_back();
                    len --;
                    s[i - 1][j].push_back(min(ans[ac][0], ans[ac][1]));
                }
            }
            if (j > 0) {
                ll v = d2[i][j - 1];
                while (v--) {
                    ac ++;
                    op[ac] = 3;
                    ans[ac][0] = s[i][j][len - 1];
                    s[i][j].pop_back();
                    len --;
                    ans[ac][1] = s[i][j][len - 1];
                    s[i][j].pop_back();
                    len --;
                    ans[ac][2] = s[i][j][len - 1];
                    s[i][j].pop_back();
                    len --;
                    s[i][j - 1].push_back(min(ans[ac][0], min(ans[ac][1], ans[ac][2])));
                }
            }
        }
        cout << "Yes\n";
        cout << ac << "\n";
        L(i, 1, ac) {
            cout << op[i] << ' ';
            L(j, 0, op[i] - 1) cout << ans[i][j] << ' ';
            cout << "\n";
        }
    }
    void main() {
        ll t;
        cin >> t;
        while (t--) {
            sol();
        }
    }
} 
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    Sednorote::main();
    return 0;
}