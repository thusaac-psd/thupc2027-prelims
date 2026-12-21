#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int NR = 2e6 + 5;
inline
int read() {
    int x = 0, f = 1;
    char c = getchar();
    for (; c < '0' || c > '9'; c = getchar()){
        if (c == '-') f = -1;
    }
    for (; c >= '0' && c <= '9'; x = x * 10 + c - '0', c = getchar());
    return x * f;
}
int n, a[NR];
vector<int> e[NR];
ll ans, f[NR];
void dfs(int u, int father){
    f[u] = 1ll * abs(a[u]);
    ll maxn1 = -1, maxn2 = -1;
    for (auto v : e[u]){
        if (v == father) continue;
        dfs(v, u);
        f[u] = max(f[u], 1ll * abs(a[u] - a[v]) + f[v]);
        if (abs(a[u] - a[v]) + f[v] > maxn1){
            maxn2 = maxn1, maxn1 = abs(a[u] - a[v]) + f[v];
        }else if (abs(a[u] - a[v]) + f[v] > maxn2){
            maxn2 = abs(a[u] - a[v]) + f[v];
        }
    }
    if (maxn1 != -1){
        ans = max(ans, maxn1 + maxn2);
    }
    ans = max(ans, f[u] + 1ll * abs(a[u]));
}
void test(){
    n = read();
    for (int i = 1; i <= n; i++){
        a[i] = read();
        e[i].clear();
    }
    for (int i = 1; i < n; i++){
        int u, v;
        u = read(), v = read();
        e[u].emplace_back(v), e[v].emplace_back(u);
    }
    ans = 0;
    dfs(1, 0);
    printf("%lld\n", ans / 2);
}
signed main(){
    int _ = read();
    while (_--){
        test();
    }
    return 0;
}
