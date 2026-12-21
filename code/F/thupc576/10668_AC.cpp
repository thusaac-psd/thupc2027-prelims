#include<bits/stdc++.h>
#define ll long long
#define rep(i, X, Y) for(int i = (X); i <= (Y); i++)
#define For(i, X, Y) for(int i = (X); i < (Y); i++)
#define per(i, X, Y) for(int i = (X); i >= (Y); i--)
#define FIO(X) freopen(#X".in", "r", stdin); freopen(#X".out", "w", stdout);
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back
#define ALL(x) x.begin(), x.end()
using namespace std;

const int N = 2e5 + 10, M = 70;

int n;
ll a[N];
ll pw2[M], pw3[M];

pii getp(ll x) {
    int c2 = 0, c3 = 0;
    while(x % 2 == 0) {
        c2++; x /= 2;
    }
    while(x % 3 == 0) {
        c3++; x /= 3;
    }
    return make_pair(c2, c3);
}
ll trans(ll x, pii p) {
    return x / pw2[p.fi] / pw3[p.se];
}

set<ll> sk;
vector<int> v[M][M];
int c[M], d[M];

struct ANS {
    int d, x, y, z;
    void chk() {
        if(x != min({x, y, z})) {
            int mn = min(y, z);
            if(y < z) {
                y = x;
            } else {
                z = x;
            }
            x = mn;
        }
    }
};

void solve() {
    sk.clear();
    rep(i, 0, M - 1) rep(j, 0, M - 1) if(!v[i][j].empty()) v[i][j].clear();
    cin >> n;
    // cout << "TEST1" << endl;
    ll sum = 0;
    rep(i, 1, n) {
        cin >> a[i];
        sum += a[i];
        pii p = getp(a[i]);
        // cout << " P :  " << i << "  " << p.fi << ' ' << p.se << "   " << k << endl;
        sk.insert(trans(a[i], p));
        v[p.fi][p.se].pb(i);
    }
    pii ps = getp(sum);
    sk.insert(trans(sum, ps));
    // cout << "TEST2" << endl;
    if(sk.size() > 1) {
        cout << "No\n"; return;
    }
    vector<ANS> ans;
    rep(i, 0, ps.fi - 1) {
        // rep(j, 0, ps.se - 1) {
        //     if(v[i][j].size() & 1) {
        //         if(v[i][j].size() < 2) {
        //             cout << "No\n"; return;
        //         }
        //         else {
        //             ANS nxt = {3, v[i][j][v[i][j].size() - 3], v[i][j][v[i][j].size() - 2], v[i][j][v[i][j].size() - 1]};
        //             v[i][j].pop_back(); v[i][j].pop_back(); v[i][j].pop_back();
        //             nxt.chk();
        //             v[i][j + 1].pb(nxt.x);
        //             ans.pb(nxt);
        //         }
        //     }
        // }
        // if(v[i][ps.se].size() & 1) {
        //     cout << "No\n"; return;
        // }
        rep(j, 0, ps.se) c[j] = v[i][j].size(), d[j] = 0;
        per(j, ps.se, 1) {
            if(c[j] < -n) {
                cout << "No\n"; return;
            }
            if(c[j] < 0) {
                c[j - 1] -= 3 * (-c[j]);
                d[j - 1] += (-c[j]);
            } else if(c[j] & 1) {
                c[j - 1] -= 3;
                d[j - 1]++;
            }
        }
        if(c[0] < 0 || (c[0] % 2 == 1)) {
            cout << "No\n"; return;
        }
        rep(j, 0, ps.se - 1) {
            // int d = ((signed int)v[i][j].size() - c[j]) / 3;
            rep(x, 1, d[j]) {
                ANS nxt = {3, v[i][j][v[i][j].size() - 3], v[i][j][v[i][j].size() - 2], v[i][j][v[i][j].size() - 1]};
                v[i][j].pop_back(); v[i][j].pop_back(); v[i][j].pop_back();
                nxt.chk();
                v[i][j + 1].pb(nxt.x);
                ans.pb(nxt);
            }
        }

        rep(j, 0, ps.se) {
            if(v[i][j].size() & 1) {
                cout << "No\n"; return;
            }
            for(int x = 0; x < v[i][j].size(); x += 2) {
                ANS nxt = {2, v[i][j][x], v[i][j][x + 1], n + 1};
                nxt.chk();
                v[i + 1][j].pb(nxt.x);
                ans.pb(nxt);
            }
        }
    }
    rep(j, 0, ps.se - 1) {
        if(v[ps.fi][j].size() % 3 != 0) {
            cout << "No\n"; return;
        }
        for(int x = 0; x < v[ps.fi][j].size(); x += 3) {
            ANS nxt = {3, v[ps.fi][j][x], v[ps.fi][j][x + 1], v[ps.fi][j][x + 2]};
            nxt.chk();
            v[ps.fi][j + 1].pb(nxt.x);
            ans.pb(nxt);
        }
    }
    cout << "Yes\n";
    cout << ans.size() << '\n';
    for(auto it : ans) {
        cout << it.d << ' ';
        if(it.d == 2) cout << it.x << ' ' << it.y << '\n';
        else cout << it.x << ' ' << it.y << ' ' << it.z << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(NULL);
    pw2[0] = 1; rep(i, 1, 62) pw2[i] = pw2[i - 1] * 2;
    pw3[0] = 1; rep(i, 1, 38) pw3[i] = pw3[i - 1] * 3;
    int T; cin >> T;
    while(T--) {
        solve();
    }
    return 0;
}