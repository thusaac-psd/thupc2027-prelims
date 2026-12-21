#include <bits/stdc++.h>
using namespace std;

#define int long long
#ifdef ONLINE_JUDGE
#define debug(...) ((void)0)
#else
void err() { cerr << endl; }
template<typename T, typename... Args>
void err(T x, Args... y) {
    cerr << x << ' ';
    err(y...);
}
#define debug(y...) err(y)
#endif

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

using ld = long double;

const double eps = 1e-6;
int sgn(ld x) {
    if (x > eps) return 1;
    if (x < -eps) return -1;
    return 0;
}

struct Matrix {
    int n;
    vector<vector<ld>> mat;
    Matrix(int n_ = 1) : n(n_) {
        cout << "mat size = " << n << '\n';
        mat.push_back({});
    }

    void add(int a, int A, int b, int B, int c, int C, int d, int D, int N) {
        vector<ld> newline(n + 1);
        if (a != -1) newline[a + 1] = A;
        if (b != -1) newline[b + 1] = B;
        if (c != -1) newline[c + 1] = C;
        if (d != -1) newline[d + 1] = D;
        newline[0] = N;
        mat.push_back(newline);
        for (auto x : newline) {
            cout << setw(2) << x << ' ';
        } cout << '\n';
    }

    tuple<int, vector<ld>> gauss(int n, int m) {
        vector<int> row(m + 1, -1);
        for (int i = 1; i <= m; ++i) row[i] = -1;
        int r = 0;

        for (int c = 1; c <= m && r < n; ++c) {
            int p = r + 1;
            for (int i = r + 1; i <= n; ++i) {
            if (fabsl(mat[i][c]) > fabsl(mat[p][c])) p = i;
            }

            if (fabsl(mat[p][c]) <= eps) continue;
            ++r;
            swap(mat[r], mat[p]);
            row[c] = r;

            ld d = mat[r][c];
            for (int j = 0; j <= m; ++j) mat[r][j] /= d;

            for (int i = 1; i <= n; ++i) {
            if (i == r || fabsl(mat[i][c]) <= eps) continue;
            ld f = mat[i][c];
            for (int j = 0; j <= m; ++j) mat[i][j] -= f * mat[r][j];
            }
        }

        for (int i = 1; i <= n; ++i) {
            bool all_zero = true;
            for (int j = 1; j <= m; ++j) {
            if (fabsl(mat[i][j]) > eps) {
                all_zero = false;
                break;
            }
            }
            if (all_zero && fabsl(mat[i][0]) > eps) return {1, {}};
        }

        vector<ld> ans(m + 1, 0);
        for (int c = 1; c <= m; ++c) {
            if (row[c] != -1) ans[c] = mat[row[c]][0];
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                cout << setw(2) << mat[i][j] << ' ';
            } cout << mat[i][0] << '\n';
        }

        if (r < m) return {2, ans};
        return {0, ans};
    }

    bool solve() {
        auto [ok, vec] = gauss(mat.size() - 1, n);
        if (ok == 1 || ok == 2) {
            return false;
        }
        if (ok == 0) {
            return false;
        }
    }
};

void solve() {
    int n;
    cin >> n;

    vector<int> a(n + 1);
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        sum += a[i];
    }
    
    if (n == 2) {
        if (a[1] == a[2]) {
            cout << "Yes\n";
            cout << 2 << ' ' << 1 << ' ' << 2 << '\n';
            return;
        }
        cout << "No\n";
        return;
    }
    if (n == 3) {
        if (a[1] == a[2] && a[2] == a[3]) {
            cout << "Yes\n";
            cout << 3 << ' ' << 1 << ' ' << 2 << ' ' << 3 << '\n';
            return;
        }
        if (a[1] == a[2] && a[1] * 2 == a[3]) {
            cout << "Yes\n";
            cout << 2 << ' ' << 1 << ' ' << 2 << '\n';
            cout << 2 << ' ' << 1 << ' ' << 3 << '\n';
            return;
        }
        if (a[1] == a[3] && a[1] * 2 == a[2]) {
            cout << "Yes\n";
            cout << 2 << ' ' << 1 << ' ' << 3 << '\n';
            cout << 2 << ' ' << 1 << ' ' << 2 << '\n';
            return;
        }
        if (a[2] == a[3] && a[2] * 2 == a[1]) {
            cout << "Yes\n";
            cout << 2 << ' ' << 2 << ' ' << 3 << '\n';
            cout << 2 << ' ' << 1 << ' ' << 2 << '\n';
            return;
        }
        cout << "No\n";
        return;
    }

    int idx = 0;
    
    vector<array<int, 2>> G;
    vector<array<int, 2>> fa;

    map<int, int> mp, fmp;

    // mp [x to idx]
    // fmp [idx to x]

    auto newNode = [&](int x) {
        if (!mp.count(x)) {
            mp[x] = idx;
            fmp[idx] = x;
            G.push_back({-1, -1});
            fa.push_back({-1, -1});
            return idx ++;
        } 
        return mp[x];
    };

    auto build = [&](auto &&self, int u, int x) -> void {
        if (x % 2 == 0) {
            int node = newNode(x / 2);
            G[u][0] = node;
            fa[node][0] = u;
            self(self, node, x / 2);
        } 
        
        if (x % 3 == 0) {
            int node = newNode(x / 3);
            G[u][1] = node;
            fa[node][1] = u;
            self(self, node, x / 3);
        }
    };


    build(build, newNode(sum), sum);

    vector<int> dep(idx);

    auto dfs = [&](auto &&self, int x, int fx) -> void {
        cout << x << ' ' << fx << endl;
        dep[x] = dep[fx] + 1;
        for (int i = 0; i <= 1; i++) {
            if (G[x][i] == -1) continue;
            self(self, G[x][i], x);
        }
    };

    dfs(dfs, 0, 0);

    for (int i = 0; i < G.size(); i++) {
        auto [l, r] = G[i];
        cout << i << ' ' << fmp[i] << ' ' << l << ' ' << r << '\n';
    }

    vector<int> cnt(idx);

    vector<int> valid(idx);

    for (int i = 1; i <= n; i++) {
        if (!mp.count(a[i])) {
            cout << "No\n";
            return;
        }
        cnt[mp[a[i]]] ++;

        auto dfs = [&](auto &&self, int x) -> void {
            if (x == -1 || valid[x]) return;
            valid[x] = 1;
            self(self, fa[x][0]);
            self(self, fa[x][1]);
        };
        dfs(dfs, mp[a[i]]);
    }

    map<array<int, 2>, int> mpedge;
    vector<array<int, 2>> edge;
    for (int i = 0; i < idx; i++) {
        for (int j = 0; j <= 1; j++) {
            if (G[i][j] != -1) {
                if (valid[i] && valid[G[i][j]]) {
                    mpedge[{i, G[i][j]}] = edge.size();
                    mpedge[{G[i][j], i}] = edge.size();
                    cout << edge.size() << ' ' << i << ' ' << G[i][j] << '\n';
                    edge.push_back({i, G[i][j]});
                }
            } 
        }
    }

    Matrix mat(edge.size());

    auto addClause = [&](int a, int b, int c, int d, int N) -> void {
        // a + b + N = 2 * c + 3 * d
        // a + b + (-2) * c + (-3) * d = -N
        mat.add(a, 1, b, 1, c, -2, d, -3, -N);
    };
    
    for (int i = 0; i < idx; i++) {
        array<int, 2> sons{-1, -1}, fas{-1, -1};
        for (int j = 0; j <= 1; j++) {
            if (G[i][j] != -1) {
                int fx = i, x = G[i][j];
                int fxnum = fmp[fx], xnum = fmp[x];

                if (j == 0) {
                    assert(fxnum == xnum * 2);
                }
                if (j == 1) {
                    assert(fxnum == xnum * 3);
                }

                sons[j] = mpedge[{fx, x}];
            }
        }
        for (int j = 0; j <= 1; j++) {
            if (fa[i][j] != -1) {
                int fx = fa[i][j], x = i;
                int fxnum = fmp[fx], xnum = fmp[x];

                if (j == 0) {
                    assert(fxnum == xnum * 2);
                }
                if (j == 1) {
                    assert(fxnum == xnum * 3);
                }

                fas[j] = mpedge[{fx, x}];
            }
        }

        if (i) addClause(sons[0], sons[1], fas[0], fas[1], cnt[i]);
        else addClause(sons[0], sons[1], -1, -1, -1);
    }

    if (!mat.solve()) {
        cout << "No\n";
        return;
    }

    vector<int> f(edge.size());
    for (int i = 0; i < edge.size(); i++) {
        ld flow = mat.mat[i][0];
        int Flow = (flow + 0.5);
        if (fabs(flow - Flow) > eps) {
            cout << "No\n";
            return;
        }
        f[i] = Flow;
    }

    vector<array<int, 2>> cal;
    for (int i = 0; i < idx; i++) {
        if (valid[i]) {
            cal.push_back({dep[i], i});
        }
    }

    sort(cal.begin(), cal.end());

    vector<queue<int>> have(idx);

    for (int i = 1; i <= n; i++) {
        have[mp[a[i]]].push(i);
    }

    vector<vector<int>> ans;

    for (auto [depx, x] : cal) {
        for (int i = 0; i <= 1; i++) {
            int Fa = fa[x][i];
            if (Fa == -1) continue;
            int edgeid = mpedge[{i, Fa}];
            if (i == 0) {
                for (int j = 1; j <= f[edgeid]; j++) {
                    vector<int> vec;
                    for (int k = 1; k <= 2; k++) {
                        vec.push_back(have[mp[a[i]]].front());
                        have[mp[a[i]]].pop();
                    }
                    int mi = min(vec[0], vec[1]);
                    have[mp[a[i] * 2]].push(mi);
                    ans.push_back(vec);
                }
            } else {
                for (int j = 1; j <= f[edgeid]; j++) {
                    vector<int> vec;
                    for (int k = 1; k <= 3; k++) {
                        vec.push_back(have[mp[a[i]]].front());
                        have[mp[a[i]]].pop();
                    }
                    int mi = min({vec[0], vec[1], vec[2]});
                    have[mp[a[i] * 3]].push(mi);
                    ans.push_back(vec);
                }
            }
        }
    }

    cout << "Yes\n";
    cout << ans.size() << '\n';
    for (auto vec : ans) {
        cout << vec.size() << ' ';
        for (auto x : vec) {
            cout << x << ' ';
        } cout << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) solve();
    return 0;
}