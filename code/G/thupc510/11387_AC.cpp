#include <bits/stdc++.h>
#define int long long
#define endl "\n"

using namespace std;

const int N=3e5+10, inf=1e18;
int n, m, s, l, vis1[N], vis2[N], q[N], vis[N];
vector<vector<pair<int, int> > > e, E;

void bfs(vector<int> st, vector<vector<pair<int, int> > > e, int *vis) {
    fill(vis+1, vis+n+1, 0);
    queue<int> q;
    for (int x:st) {
        vis[x]=1;
        q.push(x);
    }
    while (!q.empty()) {
        int x=q.front(); q.pop();
        for (auto [y, z]:e[x]) {
            if (vis[y]) continue;
            vis[y]=1;
            q.push(y);
        }
    }
}

struct edge {
    int x, y, z;
    bool operator<(const edge &b) const {
        return z>b.z;
    }
};

int fa[N];

int find(int x) {
    if (x==fa[x]) return x;
    return fa[x]=find(fa[x]);
}

void solve() {
    cin>>n>>m;
    e.clear();
    e.resize(n+2);
    E.clear();
    E.resize(n+2);
    for (int i=1; i<=m; i++) {
        int x, y, z;
        cin>>x>>y>>z;
        e[x].emplace_back(y, z);
        E[y].emplace_back(x, z);
    }
    cin>>s>>l;
    for (int i=1; i<=l; i++) cin>>q[i];
    n++;
    for (int i=1; i<=l; i++) {
        e[q[i]].emplace_back(n, inf);
        E[n].emplace_back(q[i], inf);
    }
    bfs({s}, e, vis1);
    bfs({n}, E, vis2);
    __int128 nope=0, sum=0;
    for (int i=1; i<=n; i++) vis[i]=vis1[i]&&vis2[i];
    vector<edge> ee;
    for (int x=1; x<=n; x++)
        for (auto [y, z]:e[x]) {
            sum+=z;
            if (!vis[x] || !vis[y]) nope+=z;
            else {
                ee.push_back({x, y, z});
            }
        }
    sort(ee.begin(), ee.end());
    __int128 mx=0;
    iota(fa+1, fa+n+1, 1);
    for (auto [x, y, z]:ee) {
        x=find(x);
        y=find(y);
        if (x!=y) {
            fa[x]=y;
            mx+=z;
        }
    }
    cout<<(long long)(sum-nope-mx)<<endl;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T=1;
    // cin>>T;
    while (T--) solve();
    return 0;
}