#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
const int N = 2e6 + 5;

int n; vector<int> tr[N];
int dep[N],a[N],b[N],fa[N][22];
vector<int> v[N];

void dfs(int u,int F) {
    fa[u][0] = F; dep[u] = dep[F] + 1;
    for(int v : tr[u]) if(v != F) dfs(v,u);
}
int lca(int u,int v) {
    if(dep[u] < dep[v]) swap(u,v);
    int t = dep[u] - dep[v];
    for(int k(21); k >= 0; --k) if(t >> k & 1) u = fa[u][k];
    for(int k(21); k >= 0; --k) if(fa[u][k] != fa[v][k])
        u = fa[u][k] , v = fa[v][k];
    return u == v ? u : fa[u][0];
}

bool intr[N],flag[N]; int rt;
ll calc(vector<int> id) {
    if(id.empty()) return 0;
    rt = 0; int res(0); ll ans(0);
    for(int i(1); i <= n; ++i) flag[i] = intr[i] = 0;
    for(auto it = id.begin(); it != id.end(); it++) {
        int delta;
        if(it == id.end() - 1) delta = a[v[*it][0]];
        else delta = a[v[*it][0]] - a[v[*(it + 1)][0]];
        for(int pt : v[*it]) {
            if(!rt) {
                rt = pt; intr[rt] = flag[rt] = 1;
                continue;
            }
            if(intr[pt]) {
                flag[pt] = 1;
                for(int v : tr[pt]) 
                    if(intr[v] && !flag[v]) --res;
                ++res;
                continue;
            }
            int L = lca(rt,pt);
            if(L == pt) {
                flag[pt] = 1;
                do {rt = fa[rt][0]; intr[rt] = 1;} while(rt != pt);
                continue;
            }
            if(L == rt) {
                flag[pt] = 1;
                while(!intr[pt]) intr[pt] = 1,pt = fa[pt][0];
                if(!flag[pt]) ++res;
                continue;
            }
            if(!flag[rt]) ++res;
            do {rt = fa[rt][0]; intr[rt] = 1;} while(rt != L);
            flag[pt] = 1;
            while(pt != L) {intr[pt] = 1; pt = fa[pt][0];}
        }
        ans += (ll)delta * res;
    }
    return ans;
}

void work() {
    cin >> n;
    for(int i(1); i <= n; ++i) v[i].clear() , tr[i].clear();
    for(int i(1); i <= n; ++i) cin >> a[i] , b[i] = a[i]; 
    for(int i(1); i < n; ++i) {
        int u,v; cin >> u >> v;
        tr[u].push_back(v); tr[v].push_back(u);
    }

    sort(b + 1,b + 1 + n);
    int m = unique(b + 1,b + 1 + n) - b - 1;
    for(int i(1); i <= n; ++i) {
        int id = lower_bound(b + 1,b + 1 + m,a[i]) - b;
        v[id].push_back(i);
    }

    dfs(1,0);
    for(int k(1); k < 22; ++k) 
        for(int u(1); u <= n; ++u) fa[u][k] = fa[fa[u][k - 1]][k - 1];

    vector<int> id1,id2;
    for(int i(m); i >= 1; --i)
        if(a[v[i][0]] > 0) id2.push_back(i);
    for(int i(1); i <= m; ++i) 
        if(a[v[i][0]] < 0) id1.push_back(i),a[v[i][0]] = -a[v[i][0]];

    ll ans = calc(id1) + calc(id2);

    ans = -ans;
    for(int i(1); i <= n; ++i) ans += abs(a[i]);
    cout << ans << "\n";
}

int main() {

    // freopen("input.txt","r",stdin);

    int T; cin >> T;
    while(T--) work();

    return 0;
}