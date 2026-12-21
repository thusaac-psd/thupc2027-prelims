#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e3 + 5, mod = 1e9 + 7;
int T, n, k, a[N], id[N], dep[N], u0[N], v0[N], dfn[N], tot, sz[N];
vector<int>g[N], sta;
bool vis[N], mark[N];
ll ans, f[N], tr[N];
bool cmp(int x, int y){return a[x] < a[y];}
void dfs(int u, int fa, int na){
    sta[dep[u]] = u, dfn[u] = ++tot, sz[u] = 1;
    if(vis[u] && a[u] + dep[u] == na - k){
        int cnt = na - a[u] + dep[u];
        // cerr << u << " " << na << " " << cnt << "\n";
        mark[u] = 1, u0[u] = 0;
        if(!(cnt & 1) && cnt >= 0){
            int nd = cnt >> 1;
            if(nd <= dep[u]){
                u0[u] = sta[nd];
                if(nd < dep[u])v0[u] = sta[nd + 1];
                else v0[u] = 0;
            }
        }
    }else mark[u] = 0;
    for(auto v : g[u]){
        if(v == fa)continue;
        dep[v] = dep[u] + 1;
        dfs(v, u, na);
        sz[u] += sz[v];
    }
}
int lowbit(int x){return x & (-x);}
void modi(ll &x, ll &v){
    x += v;
    if(x >= mod)x -= mod;
}
void add(int x, ll v){
    while(x <= n){
        modi(tr[x], v);
        // (tr[x] += v) %= mod;
        x += lowbit(x);
    }
}
ll query(int x){
    ll ret = 0;
    while(x){
        modi(ret, tr[x]);
        // (ret += tr[x]) %= mod;
        x -= lowbit(x);
    }
    return ret;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    cin >> T;
    while(T--){
        cin >> n >> k;
        for(int i = 1;i <= n;i++)g[i].clear(), vis[i] = 0;
        for(int i = 1;i < n;i++){
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        for(int i = 1;i <= n;i++)cin >> a[i], id[i] = i;
        sort(id + 1, id + n + 1, cmp);
        ans = n;
        sta.resize(n + 5);
        for(int i = 1;i <= n;i++){
            int RT = id[i];dep[RT] = 0, tot = 0;
            ll lst = ans;
            dfs(RT, RT, a[RT]);
            for(int j = 1;j <= n;j++)tr[j] = 0;
            for(int _ = 1;_ < i;_++){
                int j = id[_];
                if(mark[j]){
                    if(u0[j]){
                        int lca = u0[j], son = v0[j];
                        ll nw = query(dfn[lca] + sz[lca] - 1) - query(dfn[lca] - 1), delta = 0;
                        // cerr << nw << " nw\n";
                        if(son)delta = (nw - (query(dfn[son] + sz[son] - 1) - query(dfn[son] - 1)));
                        else delta = nw;
                        delta = (delta % mod + mod) % mod;
                        add(dfn[lca], delta);
                        add(dfn[j], 1);
                        // cerr << j << " f=" << f[j] << "\n";
                        // (ans += f[j]) %= mod;
                        // add(dfn[j], f[j]);
                    }else{
                        add(dfn[j], 1);
                    }
                }
            }
            // for(int j = 1;j <= n;j++)can[j].clear();
            (ans += query(n)) %= mod;
            vis[RT] = 1;
            // cout << (ans - lst) << " i=" << i << "\n";
        }
        cout << (ans + mod) % mod << "\n";
    }
    return 0;
}