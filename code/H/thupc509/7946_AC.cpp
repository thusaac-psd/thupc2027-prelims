#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
const int N = 2000005;
int t, n;
ll a[N], p[N], m[N], d[N][3];
vector<int> g[N];
void dfs(int u, int fa){
    ll max_p = 0, smx_p = 0, arg_p = -1;
    ll max_m = 0, smx_m = 0, arg_m = -1;
    for(int v: g[u]){
        if(v == fa) continue;
        dfs(v, u);
        if(p[v] > max_p) smx_p = max_p, max_p = p[v], arg_p = v;
        else if(p[v] > smx_p) smx_p = p[v];
        if(m[v] > max_m) smx_m = max_m, max_m = m[v], arg_m = v;
        else if(m[v] > smx_m) smx_m = m[v];
    }
    p[u] = max_p, m[u] = max_m;
    if(max_p > smx_p && max_m > smx_m && arg_p == arg_m){
        d[u][2] = min({d[arg_p][2], max_p - smx_p, max_m - smx_m});
        d[arg_p][2] -= d[u][2], max_p -= d[u][2], max_m -= d[u][2];
        d[u][0] = min(max(d[arg_p][0], d[arg_p][2]), max_p - smx_p);
        d[u][1] = min(max(d[arg_m][1], d[arg_m][2]), max_m - smx_m);
    }
    else{
        if(max_p > smx_p) d[u][0] = min(max(d[arg_p][0], d[arg_p][2]), max_p - smx_p);
        if(max_m > smx_m) d[u][1] = min(max(d[arg_m][1], d[arg_m][2]), max_m - smx_m);
    }
    a[u] -= a[fa];
    if(a[u] > 0) m[u] += a[u], d[u][2] += a[u];
    else p[u] += -a[u], d[u][2] += -a[u];
    // cerr << p[u] << ' ' << m[u] << ' ' << d[u][0] << ' ' << d[u][1] << ' ' << d[u][2] << endl;
}
int main(){
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> t;
    while(t--){
        cin >> n;
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1, u, v; i < n; i++){
            cin >> u >> v;
            g[u].push_back(v), g[v].push_back(u);
        }
        dfs(1, 0);
        ll ans = 2 * max(p[1], m[1]);
        if(p[1] > m[1]) ans -= min(p[1] - m[1], d[1][0]), p[1] -= min(p[1] - m[1], d[1][0]);
        if(m[1] > p[1]) ans -= min(m[1] - p[1], d[1][1]), m[1] -= min(m[1] - p[1], d[1][1]);
        ans -= min(max(p[1], m[1]), d[1][2]);
        cout << ans << '\n';
        for(int i = 1; i <= n; i++){
            p[i] = m[i] = d[i][0] = d[i][1] = d[i][2] = 0;
            g[i].clear();
        }
    }
    return 0;
}