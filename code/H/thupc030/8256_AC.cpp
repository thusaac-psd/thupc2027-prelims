#include <bits/stdc++.h>
#define int long long
using namespace std;
const int NR = 2e6 + 5;
int n, a[NR];
vector<int> e[NR];
int ans, f[NR];
void dfs(int u, int father){
    f[u] = abs(a[u]);
    int maxn1 = -1, maxn2 = -1;
    for (auto v : e[u]){
        if (v == father) continue;
        dfs(v, u);
        f[u] = max(f[u], abs(a[u] - a[v]) + f[v]);
        if (abs(a[u] - a[v]) + f[v] > maxn1){
            maxn2 = maxn1, maxn1 = abs(a[u] - a[v]) + f[v];
        }else if (abs(a[u] - a[v]) + f[v] > maxn2){
            maxn2 = abs(a[u] - a[v]) + f[v];
        }
    }
    if (maxn1 != -1){
        ans = max(ans, maxn1 + maxn2);
    }
    ans = max(ans, f[u] + abs(a[u]));
}
void test(){
    cin >> n;
    for (int i = 1; i <= n; i++){
        cin >> a[i];
        e[i].clear();
    }
    for (int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        e[u].emplace_back(v), e[v].emplace_back(u);
    }
    ans = 0;
    dfs(1, 0);
    cout << ans / 2 << endl;
}
signed main(){
    int _;
    cin >> _;
    while (_--){
        test();
    }
    return 0;
}
