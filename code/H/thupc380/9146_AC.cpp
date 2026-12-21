#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
const int N = 2e6 + 10;
typedef long long LL;
const LL INF = 2e15;
int T, n, dis[N];
LL a[N], res;
LL up[N], down[N]; // up[i] 表示 i 差分父亲， down[i] 表示 i 向下差分
vector< int > E[N];
void dfs(int x, int fa) { // 所有路径答案的 max
    down[x] = max(down[x], abs(a[x]));
    up[x] = max(up[x], abs(a[x]));
    res = max(res, abs(a[x]));
    for(auto v : E[x]) {
        if(v == fa) continue;
        dfs(v, x);
        res = max(res, (down[x] + up[v] + abs(a[v] - a[x])) / 2LL);
        down[x] = max(down[x], down[v] + abs(a[x] - a[v]));
        up[x] = max(up[x], up[v] + abs(a[x] - a[v]));
    }
}
inline void solve() {
    scanf("%d", &n); res = 0;
    for(int i = 1; i <= n; i ++ ) E[i].clear();
    for(int i = 1; i <= n; i ++ ) scanf("%lld", &a[i]);
    for(int i = 1; i <= n; i ++ ) up[i] = down[i] = 0;
    for(int i = 1; i < n; i ++ ) {
        int u, v;
        scanf("%d%d", &u, &v);
        E[u].pb(v); E[v].pb(u);
    }
    dfs(1, 0);
    printf("%lld\n", res);
}
int main() {
    scanf("%d", &T);
    while(T -- ) solve();
    return 0;
}
/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
*/