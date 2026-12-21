#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2e3 + 5, MOD = 1e9 + 7;
using ll = long long;
ll qpow(ll x, ll y){
    ll res = 1;
    for (; y; y >>= 1, x = x * x % MOD) if (y & 1) res = res * x % MOD;
    return res;
}
void add(ll &x, ll y){
    x += y;
    if (x >= MOD) x -= MOD;
}
void dec(ll &x, ll y){
    x -= y;
    if (x < 0) x += MOD;
}
vector<int> G[MAXN];
int pw[MAXN], inv[MAXN];
int a[MAXN], id[MAXN];
int dep[MAXN], color[MAXN], cnt[MAXN];
ll sum[MAXN], sc[MAXN];
void dfs(int u, int fa, int rt){
    for (auto v: G[u]){
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        cnt[v] = cnt[u] + (dep[u] == a[u] - a[rt]);
        color[v] = color[u] ? color[u] : v;
        dfs(v, u, rt);
    }
}
unordered_map<int, vector<int>> mu, mv, ma;
int main(){
    int T;
    cin >> T;
    while (T--){
        int n, k;
        cin >> n >> k;
        pw[0] = 1;
        for (int i = 1; i <= n; i++) pw[i] = pw[i - 1] * 2 % MOD;
        inv[0] = 1;
        for (int i = 1; i <= n; i++) inv[i] = qpow(i, MOD - 2);
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for (int i = 1; i <= n; i++) cin >> a[i], id[i] = i;
        sort(id + 1, id + n + 1, [](int x, int y){return a[x] < a[y];});
        ll ans = n;
        int d = -k / 2;
        for (int i = 1; i <= n; i++){
            dep[i] = 0, cnt[i] = 0, color[i] = 0;
            dfs(i, 0, i);
            for (int j = 1; j <= n; j++){
                if (i == j) continue;
                if (k == 0){
                    if (dep[j] == a[j] - a[i]) add(ans, pw[cnt[j] - 1]);
                }else if (k > 0){
                    if (dep[j] + k == abs(a[j] - a[i])) add(ans, (MOD + 1) / 2);
                }else{
                    if (k & 1){
                        if (dep[j] + k == abs(a[j] - a[i])) add(ans, (MOD + 1) / 2);
                    }else{
                        if (dep[j] == d) dec(ans, 1);
                        if (dep[j] + k == abs(a[j] - a[i]) && a[i] != a[j]) dec(ans, (MOD + 1) / 2);
                    }
                }
            }
            if (k >= 0 || k % 2) continue;
            mu.clear();
            mv.clear();
            ma.clear();
            for (int j = 1; j <= n; j++){
                if (i == j) continue;
                if (dep[j] == d) ma[a[j]].push_back(color[j]);
                ma[a[j] + dep[j] + d + k].push_back(0);
                ma[a[j] - dep[j] - d - k].push_back(0);
                mu[a[j] + dep[j]].push_back(j);
                mv[a[j] - dep[j]].push_back(j);
            }
            for (int j = 1; j <= n; j++) cnt[j] = sum[j] = sc[j] = 0;
            // cerr << "==============" << i << endl;
            // cerr << "????" << ans << endl;
            for (auto [na, vec]: ma){
                // cerr << "aaa" << na << ' ' << ans << endl;
                ll num = 1;
                for (auto c: vec){
                    if (c == 0) continue;
                    // cerr << "color " << c << endl;
                    num = num * inv[cnt[c] + 1] % MOD;
                    num = num * (++cnt[c] + 1) % MOD;
                }
                add(ans, num);
                dec(ans, 1);
                ll all = 0, allc = 0;
                for (auto u: mu[na - d - k]){
                    if (a[u] >= na) continue;
                    // cerr << "u " << u << endl;
                    add(ans, num * inv[cnt[color[u]] + 1] % MOD);
                    dec(ans, 1);
                    add(all, num * inv[cnt[color[u]] + 1]);
                    add(sum[color[u]], num * inv[cnt[color[u]] + 1]);
                    allc++;
                    sc[color[u]]++;
                }
                for (auto u: mv[na + d + k]){
                    if (a[u] <= na) continue;
                    // cerr << "v " << u << ' ' << na + d + k << endl;
                    add(ans, num * inv[cnt[color[u]] + 1] % MOD);
                    dec(ans, 1);
                    add(ans, inv[cnt[color[u]] + 1] * (all - sum[color[u]] + MOD) % MOD);
                    dec(ans, allc - sc[color[u]]);
                }
                for (auto u: mu[na - d - k]) sum[color[u]] = sc[color[u]] = 0;
                // cerr << "bbb" << na << ' ' << ans << endl;
                for (auto c: vec) cnt[c]--;
            }
            // cerr << "!!!!" << ans << endl;
        }
        cout << ans << '\n';
    }
    return 0;
}