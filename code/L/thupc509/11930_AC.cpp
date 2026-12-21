#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
const int MOD = 1e9 + 7;
const int N = 2005;
int t, n, k, a[N], dep[N], cnt[N], stk[N], top;
ll p[N], ans, inv[N];
vector<int> g[N];
ll qpow(ll n, ll k){
    ll res = 1;
    while(k > 0){
        if(k & 1) res = res * n % MOD;
        n = n * n % MOD;
        k >>= 1;
    }
    return res;
}
void dfs(int u, int f){
    dep[u] = dep[f] + 1;
    for(int v: g[u]) if(v != f) dfs(v, u);
}
bool cmp(int u, int v){
    if(a[u] == a[v]) return u > v;
    return a[u] > a[v];
}
void dfs1(int u, int f, int r){
    dep[u] = dep[f] + 1;
    stk[top++] = u;
    if(u != r && cmp(u, r) && dep[u] - 1 + k == a[u] - a[r]){
        cnt[stk[top + k / 2]]++;
    }
    for(int v: g[u]) if(v != f) dfs1(v, u, r);
    top--;
}
void dfs2(int u, int f, ll prod){
    p[u] = 1;
    bool ok = false;
    for(int v: g[u]) if(v != f){
        if(cnt[v]) ok = true;
        p[u] = p[u] * (cnt[v] + 1) % MOD;
    }
    if(ok){
        ans = (ans + prod * (p[u] - 1 + MOD)) % MOD;
    }
    for(int v: g[u]){
        if(v == f) continue;
        dfs2(v, u, prod * p[u] % MOD * inv[cnt[v] + 1] % MOD);
    }
}
void dfs3(int u, int f, int r, ll prod){
    dep[u] = dep[f] + 1;
    if(u != r && cmp(u, r) && dep[u] - 1 == a[u] - a[r]){
        ans = (ans + prod) % MOD;
        prod = prod * 2 % MOD;
    }
    for(int v: g[u]) if(v != f) dfs3(v, u, r, prod);
}
int main(){
    ios::sync_with_stdio(false), cin.tie(nullptr);
    inv[1] = 1;
    for(int i = 2; i < N; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    cin >> t;
    while(t--){
        for(int i = 1; i <= n; i++) g[i].clear();
        cin >> n >> k;
        for(int i = 1, u, v; i < n; i++){
            cin >> u >> v;
            g[u].push_back(v), g[v].push_back(u);
        }
        for(int i = 1; i <= n; i++) cin >> a[i];
        ans = n;
        if(k > 0 || k & 1){
            for(int i = 1; i <= n; i++){
                dfs(i, 0);
                for(int j = i + 1; j <= n; j++){
                    if(dep[j] - 1 + k == abs(a[i] - a[j])) ans++;
                }
            }
            cout << ans << '\n';
            continue;
        }
        if(k < 0){
            for(int i = 1; i <= n; i++){
                fill(cnt + 1, cnt + n + 1, 0);
                dfs1(i, 0, i);
                // cerr << i << ' ' << ans << ' ';
                dfs2(i, 0, 1);
                // cerr << ans << endl;
            }
        }
        else{
            for(int i = 1; i <= n; i++) dfs3(i, 0, i, 1);
        }
        cout << ans << '\n';
    }
    return 0;
}