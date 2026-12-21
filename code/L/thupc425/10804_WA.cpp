// Time: 2026-12-13 14:43:50

#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e3 + 5;
const int MOD = 1e9 + 7;
int T, n, k;
int a[MAXN], pow2[MAXN];
vector<int> G[MAXN], ord;

int dep[MAXN], fa[MAXN], cnt[MAXN], dp[MAXN];
void bfs(int start) {
    fill(dep, dep + n + 5, -1);
    fill(fa, fa + n + 5, -1);
    ord.clear();

    dep[start] = 0, fa[start] = 0;
    queue<int> q({start});

    while (!q.empty()) {
        int cur = q.front();
        q.pop(), ord.push_back(cur);
        for (int nxt : G[cur]) {
            if (nxt == fa[cur]) continue;
            dep[nxt] = dep[cur] + 1, fa[nxt] = cur;
            q.push(nxt);
        }
    }
}

int solve() {
    int ans = n;
    if (k > 0 || (k < 0 && k % 2 != 0)) {
        for (int i = 1; i <= n; i++) {
            bfs(i);
            for (int j = i + 1; j <= n; j++)
                if (abs(a[i] - a[j]) == dep[j] + k) ans = (ans + 1) % MOD;
        }
        return ans;
    }

    int d = -k / 2;
    if (!k) {
        for (int i = 1; i <= n; i++) {
            bfs(i);
            fill(cnt, cnt + n + 5, 0);
            fill(dp, dp + n + 5, 0);
            for (int j = 1; j <= n; j++) {
                if (i == j) continue;
                if (a[j] - a[i] == k + dep[j]) {
                    if (a[i] == a[j] && j < i) continue;
                    if (dep[j] >= d) {
                        int tmp = j;
                        for (int step = 0; step < d; step++) tmp = fa[tmp];
                        cnt[tmp]++;
                    }
                }
            }
            for (int j = ord.size() - 1; j >= 0; j--) {
                int u = ord[j];
                // cerr << i << " " << j << " ->" << u << "\n";
                int tmp = ((pow2[cnt[u]] - 1) % MOD + MOD) % MOD;
                for (int nxt : G[u]) {
                    if (nxt == fa[u]) continue;
                    tmp = (tmp + pow2[cnt[u]] * dp[nxt]) % MOD;
                }
                dp[u] = tmp;
            }

            for (int nxt : G[i]) {
                if (nxt == fa[i]) continue;
                ans = (ans + dp[nxt]) % MOD;
            }
        }
        return ans;
    }

    for (int i = 1; i <= n; i++) {
        bfs(i);
        for (int j = i + 1; j <= n; j++)
            if (abs(a[i] - a[j]) == dep[j] + k) ans = (ans + 1) % MOD;
    }
    for (int i = 1; i <= n; i++) {
        bfs(i);
        map<int, int> mp;
        for (int x = 1; x <= n; x++)
            if (dep[x] == d) mp[a[x]]++;
        for (auto &p : mp) {
            int c = p.second;
            if (c >= 3) {
                int ways = ((pow2[c] - 1 - c - c * (c - 1) / 2) % MOD + MOD) % MOD;
                ans = (ans + ways) % MOD;
            }
        }
    }
    return ans;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    //	freopen("file.in","r",stdin);
    //	freopen("file.out","w",stdout);

    pow2[0] = 1;
    for (int i = 1; i <= 2e3; i++) pow2[i] = pow2[i - 1] * 2 % MOD;

    cin >> T;
    while (T--) {
        cin >> n >> k;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for (int i = 1; i <= n; i++) cin >> a[i];
        cout << solve() << "\n";
    }

    return 0;
}