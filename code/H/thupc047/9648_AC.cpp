#include <bits/stdc++.h>

using namespace std;

#define int long long

int T; 

const int N = 2e6 + 20;
const int INF = 1e18;

int n, a[N]; 

vector<int> G[N];

int c[N], ans; 


void dfs(int u, int fa) {
    int mx1 = llabs(a[u]), mx2 = mx1; 
    c[u] = llabs(a[u]); 
    for (auto v : G[u]) {
        if (v == fa) continue;
        dfs(v, u); 
        int val = llabs(a[u] - a[v]) + c[v]; 
        c[u] = max(c[u], val);
        if (val > mx1) mx2 = mx1, mx1 = val; 
        else if(val > mx2) mx2 = val;
    }
    ans = max(ans, mx1 + mx2); 
}

void slv() {
    cin >> n; for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1, 0); 
    cout << ans / 2 << '\n';
    for (int i = 1; i <= n; ++i) G[i].clear(); 
    for (int i = 1; i <= n; ++i) c[i] = 0;
    ans = 0;
}

signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> T;
    while (T--) slv(); 

    return 0; 
}
/*
in:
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
out:
3
5
2
5
5
4000000000
0
*/
