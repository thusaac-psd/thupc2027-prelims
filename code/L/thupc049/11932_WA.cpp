#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e3 + 5, MOD = 1e9 + 7, MAXK = 12;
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
int pw[MAXN];
int a[MAXN];
int dep[MAXN], fa[MAXN][MAXK], cnt[MAXN];
int kth(int u, int k){
    for (int i = MAXK - 1; i >= 0; i--){
        if ((k >> i) & 1) u = fa[u][i]; 
    }   
    return u;
}
int sum[MAXN], ssum[MAXN], k;
void dfs1(int u){
    for (int i = 1; i < MAXK; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for (auto v: G[u]){
        if (v == fa[u][0]) continue;
        fa[v][0] = u;
        dep[v] = dep[u] + 1;
        dfs1(v);
    }
}
ll ans = 0;
void dfs2(int u){
    for (auto v: G[u]){
        if (v == fa[u][0]) continue;
        cnt[v] = cnt[u] + ssum[u] - sum[v];
        dfs2(v);
    }
}
vector<int> vecu[MAXN], vecv[MAXN], veca[MAXN];
unordered_map<int, int> mu, mv, ma;
int totu = 0, totv = 0, tota = 0;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--){
        int n;
        cin >> n >> k;
        pw[0] = 1;
        for (int i = 1; i <= n; i++) pw[i] = pw[i - 1] * 2 % MOD;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for (int i = 1; i <= n; i++) cin >> a[i];
        ans = n;
        if (k > 0 || -k % 2 == 1){
            for (int r = 1; r <= n; r++){
                dep[r] = 0;
                fa[r][0] = 0;
                dfs1(r);
                for (int u = r + 1; u <= n; u++){
                    if (dep[u] + k == abs(a[u] - a[r])) add(ans, 1);
                }
            }
            cout << ans << '\n';
            continue;
        }
        for (int r = 1; r <= n; r++){
            dep[r] = 0;
            fa[r][0] = 0;
            dfs1(r);
            for (int u = 1; u <= n; u++) sum[u] = ssum[u] = 0;
            for (int u = 1; u <= n; u++){
                if (a[u] < a[r] || (a[u] == a[r] && u <= r)) continue;
                if (k == 0){
                    if (a[u] == dep[u] + a[r]){
                        ssum[u]++;
                    }
                }else{
                    int f = kth(u, -k / 2 - 1), ff = fa[f][0];
                    if (a[u] - a[r] == dep[ff] + k / 2){  
                        // cerr << "?????" << r << ' ' << u << ' ' << f << endl;
                        sum[f]++;
                        ssum[ff]++; 
                    }
                }
            }
            cnt[r] = 0;
            dfs2(r);
            for (int u = 1; u <= n; u++){
                add(ans, (pw[ssum[u]] - 1) * pw[cnt[u]] % MOD);
            }
            // cerr << r << ' ' << ans << endl;
        }
        cout << ans << '\n';
    }
    return 0;
}