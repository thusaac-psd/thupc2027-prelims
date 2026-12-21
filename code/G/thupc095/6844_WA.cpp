#include <bits/stdc++.h>
#define ll long long 
#define pii pair <int, int>
#define fi first
#define se second

using namespace std;
const int N = 3e5+5; 
int n, m, mk[N], S, q, vs[N], tp[N], vs1[N]; 
struct eg {
    int x, y, w; 
}es[N]; 
vector <pii> et[N], et2[N]; 
set <int> e[N]; 

void upd (int); 
void chk (int p) {
    if (mk[p] || e[p].size() != 1) return; 
    int t = *e[p].begin(); 
    upd(t); 
}

void upd (int p) {
    vs[p] = 1; 
    e[es[p].x].erase(p); e[es[p].y].erase(p); 
    chk(es[p].x); chk(es[p].y); 
}

void dfs (int p) {
    if (vs1[p]) return; 
    vs1[p] = 1; 
    for (auto [i, id] : et[p]) {
        tp[id] = 1; 
        dfs(i); 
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
        e[x].insert(i); e[y].insert(i); 
    }
    cin >> S >> q; dfs(S); 
    for (int i = 1;i <= q;i++) {
        int x; cin >> x; mk[x] = 1; 
    }
    memset(vs1, 0, sizeof vs1); swap(et, et2); 
    for (int i = 1;i <= n;i++) if (mk[i]) dfs(i); 
    sort(es+1, es+1+m, [&](eg x, eg y) { return x.w < y.w; }); 
    for (int i = 1;i <= n;i++) chk(i); 
    for (int i = 1;i <= m;i++) if (!tp[i]) upd(i); 
    ll ans = 0; 
    for (int i = 1;i <= m;i++) {
        if (!vs[i]) {
            ans += es[i].w; 
            upd(i); 
        }
    }
    cout << ans; 
    return 0; 
}