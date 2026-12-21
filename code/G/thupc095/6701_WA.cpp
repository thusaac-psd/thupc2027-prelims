#include <bits/stdc++.h>
#define ll long long 

using namespace std;
const int N = 3e5+5; 
int n, m, mk[N], S, q, vs[N]; 
struct eg {
    int x, y, w; 
}es[N]; 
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

int main () {
    ios::sync_with_stdio(0); 
    cin.tie(0); cout.tie(0); 
    cin >> n >> m; 
    for (int i = 1;i <= m;i++) {
        int x, y, w; cin >> x >> y >> w; 
        es[i].x = x; es[i].y = y; es[i].w = w; 
        e[x].insert(i); e[y].insert(i); 
    }
    cin >> S >> q; 
    for (int i = 1;i <= q;i++) {
        int x; cin >> x; mk[x] = 1; 
    }
    sort(es+1, es+1+m, [&](eg x, eg y) { return x.w < y.w; }); 
    for (int i = 1;i <= n;i++) chk(i); 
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