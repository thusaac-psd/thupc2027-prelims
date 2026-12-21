#include<bits/stdc++.h>
#define int long long
#define fo(i, l, r) for(int i = (l); i <= (r); ++i)
using namespace std;
const int N = 2000005;
int T, n, a[N], f[N], g[N];
vector<int> e[N];
inline void dfs(int u, int fa){
    for(auto v : e[u]){
        if(v == fa) continue;
        dfs(v, u);
    }
    int mx = max(0ll, -a[u]), mx2 = max(0ll, -a[u]);
    for(auto v : e[u]){
        if(v == fa) continue;
        if(f[v] > mx){
            mx2 = mx, mx = f[v];
        }else if(f[v] > mx2){
            mx2 = f[v];
        }
        if(g[v] > mx){
            mx2 = mx, mx = g[v];
        }else if(g[v] > mx2){
            mx2 = g[v];
        }
    }
    f[u] = mx + max(0ll, a[u] - a[fa]);
    g[u] = mx2 + min(0ll, a[u] - a[fa]);
    return;
}
signed main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> T; while(T--){
        cin >> n; fo(i, 1, n) cin >> a[i];
        fo(i, 2, n){
            int u, v; cin >> u >> v;
            e[u].push_back(v), e[v].push_back(u);
        }
        dfs(1, 0);
        cout << f[1] + g[1] << '\n';
        fo(i, 1, n) e[i].clear();
    }
    return 0;
}