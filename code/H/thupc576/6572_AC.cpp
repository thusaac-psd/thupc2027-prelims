#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXN = 2e6 + 5;
int n, tot;
vector<int> eg[MAXN];
ll a[MAXN], f[MAXN], g[MAXN];

void upd(int u, ll x){
    if(x <= 0) return;
    if(x > f[u]) g[u] = f[u], f[u] = x;
    else if(x > g[u]) g[u] = x;
}

void dfs(int u, int fa){
    f[u] = g[u] = 0;
    ll pu = max(0LL, -a[u]), qu = max(0LL, a[u]);
    for(auto v : eg[u]){
        if(v == fa) continue;
        dfs(v, u);
        ll pv = max(0LL, -a[v]), qv = max(0LL, a[v]);
        ll p = pv - pu, q = qv - qu;
		if(p < q) swap(p, q);
        upd(u, f[v] + p);
        upd(u, g[v] + q);
    }
}

void solve(){
    cin >> n, tot = 0;
    for(int i = 1; i <= n; i++) cin >> a[i], eg[i].clear();
    for(int i = 1; i < n; i++){
        int u, v; cin >> u >> v;
        eg[u].push_back(v), eg[v].push_back(u);
    }
    dfs(1, 0);
    cout << abs(a[1]) + f[1] + g[1] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    while(T--) solve();

    return 0;
}
