#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 10;
int a[N];
vector<vector<int> > e(N);
int n;
int dep[N], fa[N];
int dfn[N];
int len = 0;

void dfs(int u, int pa) {
    dep[u] = dep[pa] + 1;
    fa[u] = pa;
    dfn[++len] = u;
    for(int v : e[u]) {
        if(v == pa) {
            continue;
        }
        dfs(v, u);
    }
}


void solve() {
    cin >> n;
    for(int i = 1 ; i <= n;i++) {
        cin >> a[i];
    }
    for(int i = 1;i <= n;i++) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    for(int i = 1;i <= len;i++) {
        cout << dfn[i] << ' ';
    }
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T;
    cin >> T;
    while(T--) {
        solve();
    }
    return 0;
}