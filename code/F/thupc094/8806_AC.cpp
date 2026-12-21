#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
#define REP(i,a,b) for(int i=(a);i<=(b);i++)
#define DEP(i,a,b) for(int i=(a);i>=(b);i--)
#define MAX(a,b) (a)=max((a),(b))
#define MIN(a,b) (a)=min((a),(b))
#define ADD(a,b) (a)=((a)+(b))%mod
#define MUL(a,b) (a)=(((a)%mod)*((b)%mod))%mod
#define SZ(a)    ((int)a.size())
#define ALL(a)   (a).begin(),(a).end()
#define int long long
using namespace std;
typedef long long ll;
typedef pair<ll,int> pii;

namespace Yyydrasil {

    const int mxN = 2e5 + 5;
    vector<int> s[65][45];
    struct S { int len, a, b, c; }; vector<S> ans;
    int n, a[mxN], sum, g;
    int S2, S3;

    void clr() {
        REP(i, 0, S2) {
            REP(j, 0, S3) {
                s[i][j].clear();
            }
        }
        ans.clear();
        sum = g = S2 = S3 = 0;
    }

    void main() {
        cin >> n;
        REP(i, 1, n) {
            cin >> a[i];
            sum += a[i];
            g = __gcd(g, a[i]);
        }
        sum /= g;
        while (sum % 2 == 0) sum /= 2, S2++;
        while (sum % 3 == 0) sum /= 3, S3++;
        if (sum != 1) {
            cout << "No\n";
            clr();
            return;
        }
        REP(i, 1, n) {
            a[i] /= g;
            int s2 = 0, s3 = 0;
            while (a[i] % 2 == 0) a[i] /= 2, s2++;
            while (a[i] % 3 == 0) a[i] /= 3, s3++;
            if (a[i] != 1 || s2 > S2 || s3 > S3) {
                cout << "No\n";
                clr();
                return;
            }
            s[s2][s3].pb(i);
        }
        REP(i, 0, S2 - 1) {
            // cout << i << '\n';
            // REP(j, 0, S3) cout << SZ(s[i][j]) << ' ';
            // cout << '\n';
            DEP(j, S3, 0) {
                if (SZ(s[i][j]) % 2 != 0) {
                    int need = 1;
                    // cout << j << " need 1\n";
                    DEP(k, j - 1, 0) {
                        need = need * 3;
                        if (need <= SZ(s[i][k])) {
                            // cout << k << " enough\n";
                            while (need) {
                                int t1 = s[i][k].back(); s[i][k].pop_back();
                                int t2 = s[i][k].back(); s[i][k].pop_back();
                                int t3 = s[i][k].back(); s[i][k].pop_back();
                                if (t2 < t1) swap(t1, t2);
                                if (t3 < t1) swap(t1, t3);
                                s[i][k + 1].pb(t1);
                                ans.pb({3, t1, t2, t3});
                                need -= 3;
                            }
                            REP(kk, k + 1, j - 1) {
                                while (!s[i][kk].empty()) {
                                    int t1 = s[i][kk].back(); s[i][kk].pop_back();
                                    int t2 = s[i][kk].back(); s[i][kk].pop_back();
                                    int t3 = s[i][kk].back(); s[i][kk].pop_back();
                                    if (t2 < t1) swap(t1, t2);
                                    if (t3 < t1) swap(t1, t3);
                                    s[i][kk + 1].pb(t1);
                                    ans.pb({3, t1, t2, t3});
                                }
                            }
                            break;
                        } else {
                            need -= SZ(s[i][k]);
                        }
                    }
                    if (need) {
                        cout << "No\n";
                        clr();
                        return;
                    }
                }
            }
            REP(j, 0, S3) {
                if (SZ(s[i][j]) % 2 != 0) {
                    cout << "No\n";
                    clr();
                    return;
                }
                while (!s[i][j].empty()) {
                    int t1 = s[i][j].back(); s[i][j].pop_back();
                    int t2 = s[i][j].back(); s[i][j].pop_back();
                    if (t2 < t1) swap(t1, t2);
                    s[i + 1][j].pb(t1);
                    ans.pb({2, t1, t2, 0});
                }
            }
        }

        // cout << S2 << '\n';
        // REP(j, 0, S3) cout << SZ(s[S2][j]) << ' ';
        // cout << '\n';
        REP(j, 0, S3 - 1) {
            if (SZ(s[S2][j]) % 3 != 0) {
                cout << "No\n";
                clr();
                return;
            }
            while (!s[S2][j].empty()) {
                int t1 = s[S2][j].back(); s[S2][j].pop_back();
                int t2 = s[S2][j].back(); s[S2][j].pop_back();
                int t3 = s[S2][j].back(); s[S2][j].pop_back();
                if (t2 < t1) swap(t1, t2);
                if (t3 < t1) swap(t1, t3);
                s[S2][j + 1].pb(t1);
                ans.pb({3, t1, t2, t3});
            }
        }
        cout << "Yes\n";
        cout << SZ(ans) << '\n';
        for (auto i : ans) {
            cout << i.len << ' ';
            if (i.len == 2) cout << i.a << ' ' << i.b << '\n';
            if (i.len == 3) cout << i.a << ' ' << i.b << ' ' << i.c << '\n';
        }
        clr();
    }
}

signed main() {
    // freopen(".in", "r", stdin) ? void() : void();
    // freopen(".out", "w", stdout) ? void() : void();
    cin.tie(0) -> sync_with_stdio(false);
    int _T = 1;
    cin >> _T;
    while (_T--) Yyydrasil::main();
    return 0;
}
