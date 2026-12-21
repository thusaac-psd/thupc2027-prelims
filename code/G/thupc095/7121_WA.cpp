#include <bits/stdc++.h>
#define ll long long 
#define pii pair <int, int>
#define fi first
#define se second

using namespace std;
const int N = 3e5+5; 
int n, m, mk[N], S, q, vs[N], vs1[N], vs2[N]; 
ll ans; 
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
    if (vs[p]) return; 
    vs[p] = 1; 
    e[es[p].x].erase(p); e[es[p].y].erase(p); 
    chk(es[p].x); chk(es[p].y); 
}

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
    }
    cin >> S >> q; 
    int T = 0; 
    for (int i = 1;i <= q;i++) {
        int x; cin >> x; mk[x] = 1; 
        T = x; 
    }
    for (int i = 1;i <= m;i++) {
        int &x = es[i].x, &y = es[i].y; 
        if (mk[x]) x = T; 
        if (mk[y]) y = T; 
        if (x == y) {
            ans += es[i].w; vs[i] = 1; 
        }
        else {
            et[x].emplace_back(y, i); et2[y].emplace_back(x, i); 
            e[x].insert(i); e[y].insert(i); 
        }
    }
    dfs(S); dfs2(T); 
    sort(es+1, es+1+m, [&](eg x, eg y) { return x.w < y.w; }); 
    for (int i = 1;i <= n;i++) chk(i); 
    for (int i = 1;i <= m;i++) if (!vs1[es[i].x] || !vs2[es[i].y]) {
        upd(i); 
    }
    for (int i = 1;i <= m;i++) {
        if (!vs[i]) {
            ans += es[i].w; 
            upd(i); 
        }
    }
    cout << ans; 
    return 0; 
}