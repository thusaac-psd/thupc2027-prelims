#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e6 + 10;
typedef long long ll;
int n, deg[N], f[N];
ll a[N], b[N];
pair<ll, int> c[N];
vector<int> G[N];
void add(int x, int y) {
    G[x].push_back(y);
}
void clear() {
    for (int i = 1; i <= n; i++) {
        deg[i] = 0;
        G[i].clear();
    }
    return;
}
int Val[N];
int found(int x) {
    return f[x] == x ? x : f[x] = found(f[x]);
}
priority_queue<pair<ll, int>> pq;
void work() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i], b[i] = a[i];
    if (n == 1) {
        cout << abs(a[1]) << '\n';
        return;
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        add(u, v), add(v, u);
        deg[u] += 1, deg[v] += 1;
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 1) {
            b[i] = max(b[i], 0ll);
            pq.push({-b[i], i});
        }
    }
    while (pq.size()) {
        int x = pq.top().second; 
        pq.pop(); deg[x] -= 1;
        for (auto y : G[x]) {
            if (deg[y]) {
                b[y] = max(b[y], b[x]); deg[y]--;
                if (deg[y] == 1) pq.push({-b[y], y});
            }
        }
    }
    ll ans = 0, mxv = 0;
    ll lst = 0, now = 0;
    for (int i = 1; i <= n; i++) {
        mxv = max(mxv, b[i]);
        b[i] -= a[i]; 
        lst = max(lst, b[i]);
        f[i] = i,Val[i]=b[i];
        c[i] = {b[i], i};
    }
    sort(c + 1, c + 1 + n);
    for (int _ = n, u; _ >= 1; _--) {
        u = c[_].second;
        for (auto v : G[u]) {
			if(b[v]<b[u]||found(v)==found(u)) continue;
			// cout<<"u:"<<u<<" v:"<<v<<" found:"<<found(v)<<"\n";
			ans+=Val[found(v)]-b[u];
			f[found(v)]=found(u);
        }
    }
	ans+=Val[found(1)];
    cout << ans + mxv << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T; 
    cin >> T;
    while (T--) {
        work();
        clear();
    }
    return 0;
}