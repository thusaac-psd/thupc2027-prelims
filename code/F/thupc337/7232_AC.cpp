#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define rep(i, a, b) for (int i = (a) ; i <= (b) ; i ++)
#define per(i, a, b) for (int i = (a) ; i >= (b) ; i --)

const int N = 2e5 + 10;
const int mod = 1e9 + 7;

int n, m, X, Y, op[N][4], u[40];

ll a[N];
vector<int> v[62][40];

void solve() {
    cin >> n;

    ll g = 0, s = 0;

    rep (i, 1, n) cin >> a[i], g = __gcd(g, a[i]);
    rep (i, 1, n) a[i] /= g, s += a[i];
    
    X = Y = m = 0;
    while (s % 2 == 0) s /= 2, X ++;
    while (s % 3 == 0) s /= 3, Y ++;
    
    if (s != 1 || X + 2 * Y > n - 1) return cout << "No\n", void();
    
    rep (i, 0, X) rep (j, 0, Y) v[i][j].clear();
    
    rep (i, 1, n) {
        ll t = a[i];
        int p = 0, q = 0;

        while (t % 2 == 0) t /= 2, p ++;
        while (t % 3 == 0) t /= 3, q ++;
        
        if (t != 1 || p > X || q > Y) return cout << "No\n", void();
        v[p][q].push_back(i);
    }
    
    rep (x, 0, X - 1) {
        u[Y] = 0;
    
        per (y, Y, 1) {
            int d = v[x][y].size() - 3 * u[y];
            u[y - 1] = d < 0 ? -d : (d & 1);
            if (u[y - 1] > n) return cout << "No\n", void();
        }

        int d = v[x][0].size() - 3 * u[0];
        if (d < 0 || (d & 1)) return cout << "No\n", void();
        
        rep (y, 0, Y) {
            if (y < Y) rep (k, 1, u[y]) {
                int p = v[x][y].back(), q, r;

                v[x][y].pop_back(); q = v[x][y].back();
                v[x][y].pop_back(); r = v[x][y].back();
                v[x][y].pop_back();
                
                op[++ m][0] = 3, op[m][1] = p, op[m][2] = q, op[m][3] = r;
                v[x][y + 1].push_back(min({p, q, r}));
            }

            while (v[x][y].size()) {
                int p = v[x][y].back(), q;
            
                v[x][y].pop_back(); q = v[x][y].back();
                v[x][y].pop_back();
            
                op[++ m][0] = 2, op[m][1] = p, op[m][2] = q;
                v[x + 1][y].push_back(min(p, q));
            }
        }
    }
    
    rep (y, 0, Y - 1) {
        if (v[X][y].size() % 3) return cout << "No\n", void();
        while (v[X][y].size()) {
            int p = v[X][y].back(), q, r;
            
            v[X][y].pop_back(); q = v[X][y].back();
            v[X][y].pop_back(); r = v[X][y].back();
            v[X][y].pop_back();
            
            op[++ m][0] = 3, op[m][1] = p, op[m][2] = q, op[m][3] = r;
            v[X][y + 1].push_back(min({p, q, r}));
        }
    }

    if (v[X][Y].size() != 1) return cout << "No\n", void();
    cout << "Yes\n" << m << '\n';
    
    rep (i, 1, m) {
        cout << op[i][0];
        rep (j, 1, op[i][0]) cout << ' ' << op[i][j];
        cout << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;
    while (t--) solve();
}