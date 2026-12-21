#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, up[2000010], dw[2000010], a[2000010], ans;
vector<int> ve[2000010];

void dfs(int u, int fa) {
    vector<int> p, d;
    p.push_back(0); d.push_back(0);
    p.push_back(0); d.push_back(0);
    for(int v : ve[u]) {
        if(v == fa) continue;
        dfs(v, u);
        p.push_back(up[v]); d.push_back(dw[v]);
    }
    sort(p.begin(), p.end()); sort(d.begin(), d.end());
    for(int v : p) ans -= v;
    for(int v : d) ans -= v;
    ans += p.back(); ans += d.back();
    int tp = p.back(); p.pop_back();
    int cp = p.back();
    int td = d.back(); d.pop_back();
    int cd = d.back();
    int sh = a[u] + tp - td;
    if(sh > 0) {
        int ct = tp - cp, mn = min(sh, ct);
        //printf("? %lld %lld %lld\n", u, mn, sh);
        sh -= mn; tp -= mn;
        if(sh > 0) ans += sh, td = max(td, tp + a[u]);
        sh = 0;
    }
    else {
        int ct = td - cd, mn = min(-sh, ct);
        sh += mn; td -= mn;
        if(sh < 0) ans -= sh, tp = max(tp, a[u] - td);
        sh = 0;
    }
    //printf("!!!%lld %lld %lld %lld\n", u, tp, td, ans);
    up[u] = tp; dw[u] = td;
}

void solve() {
    scanf("%lld", &n); ans = 0;
    for(int i = 1; i <= n; i++) scanf("%lld", &a[i]), ve[i].clear();
    for(int i = 1; i < n; i++) {
        int u, v; scanf("%lld%lld", &u, &v);
        ve[u].push_back(v); ve[v].push_back(u);
    }
    dfs(1, 0);
    printf("%lld\n", ans);
}

signed main() {
    int t; scanf("%lld", &t);
    while(t--) solve();    
}
/*
10
0 1 0 0 1 0
0 1 1 1 1 0
0 1 0 0 1 0
2 0 1 1 1 0
0 1 0 0 1 0
2 0 3 0 2 1
0 1 0 0 1 0
2 0 1 1 2 1
*/