#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e6 + 10;
int n, head[N], cnt, a[N];
struct Edge{
    int to, ne;
} edge[N * 2];
void add(int fr, int to) {
    edge[++cnt] = {to, head[fr]};
    head[fr] = cnt;
}
int mx1[N], mx2[N];
void update(int x, int y) {
    if(y >= mx1[x]) {
        mx2[x] = mx1[x];
        mx1[x] = y;
    } else if(y >= mx2[x]) {
        mx2[x] = y;
    }
}
void dfs(int x, int fa) {
    for(int e = head[x]; e; e = edge[e].ne) {
        int v = edge[e].to; if(v == fa) continue;
        dfs(v, x);
        int y1 = max(a[v], 0ll) - max(a[x], 0ll);
        int y2 = max(-a[v], 0ll) - max(-a[x], 0ll);
        update(x, mx1[v] + max(y1, y2)); update(x, mx2[v] + min(y1, y2));
    }
}
void solve() {
    cin>> n;
    for(int i = 1; i <= n; i++) {
        cin>> a[i];
        head[i] = mx1[i] = mx2[i] = 0;
    } cnt = 0;
    for(int i = 1; i < n; i++) {
        int u, v; cin>> u>> v;
        add(u, v); add(v, u);
    }
    dfs(1, 0);
    cout<< abs(a[1]) + mx1[1] + mx2[1]<< "\n";
}
signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int T = 1; 
    cin>> T; 
    while(T--) solve();
    return 0;
}