#include <bits/stdc++.h>
#define ll long long 
#define pii pair <int, int>
#define fi first
#define se second

using namespace std;
const int N = 3e5+5; 
int n, m, mk[N], S, q, vs[N], vs1[N], vs2[N], T, fa[N]; 
ll ans; 
inline int find (int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
struct eg {
    int x, y, w; 
}es[N]; 
vector <pii> et[N], et2[N]; 

void dfs (int p) {
    if (vs1[p]) return; 
    vs1[p] = 1; 
    for (auto [i, id] : et[p]) {
        dfs(i); 
    }
}
void dfs2 (int p) {
    if (vs2[p]) return; 
    vs2[p] = 1; 
    for (auto [i, id] : et2[p]) {
        dfs2(i); 
    }
}

int main () {
    ios::sync_with_stdio(0); 
    cin.tie(0); cout.tie(0); 
    cin >> n >> m; 
    for (int i = 1;i <= m;i++) {
        int x, y, w; cin >> x >> y >> w; 
        es[i].x = x; es[i].y = y; es[i].w = w; 
        et[x].emplace_back(y, i); et2[y].emplace_back(x, i); 
    }
    cin >> S >> q; dfs(S); 
    for (int i = 1;i <= q;i++) {
        int x; cin >> x; mk[x] = vs1[x]; 
        T = x; 
    }
    for (int i = 1;i <= n;i++) if (mk[i]) dfs2(i); 
    sort(es+1, es+1+m, [&](eg x, eg y) { return x.w < y.w; }); 
    for (int i = 1;i <= m;i++) {
        int &x = es[i].x, &y = es[i].y; 
        if (!vs1[x] || !vs2[y]) {
            vs[i] = 1; continue; 
        }
        if (mk[x]) x = T; 
        if (mk[y]) y = T; 
    }
    for (int i = 1;i <= n;i++) fa[i] = i; 
    for (int i = m;i >= 1;i--) {
        if (vs[i]) continue; 
        int x = find(es[i].x), y = find(es[i].y);
        if (x != y) {
            fa[x] = y; 
        }
        else {
            ans += es[i].w; 
        }
    }
    cout << ans; 
    return 0; 
}