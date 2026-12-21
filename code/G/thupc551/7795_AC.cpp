#include<bits/stdc++.h>
using namespace std;
int n , m;
typedef pair<int,int> pii ;
typedef long long ll;
const int N = 5e5 + 5;
vector<pii> E[N] , G[N];
int w[N];
pii Ed[N];
int s , l;
bool ed[N];
bool vis[N] , ok1[N] , ok2[N];
void dfs(int u) {
    if(vis[u]) return ;
    vis[u] = 1;
    for(auto [v,id] : E[u]) {
        dfs(v) ;
        ok1[id] = 1;
    }
}
void dfs2(int u) {
    if(vis[u]) return ;
    vis[u] = 1;
    for(auto [v,id] : G[u]) {
        dfs2(v) ;
        ok2[id] = 1;
    }
}
struct {
    int f[N];
    bool has[N];
    void init() {
        for(int i = 1;i <= n;i++) f[i] = i , has[i] = ed[i];
    }
    int Find(int x) {
        return f[x] == x ? x : f[x] = Find(f[x]) ;
    }
    bool Merge(int x,int y) {
        x = Find(x) , y  =Find(y);
        if(x != y) {
            if(has[x] && has[y]) return 0;
            f[x] = y;
            has[y] |= has[x];
            return 1;
        }
        else {
            return 0;
            // if(has[x]) return 0;
            // has[x] = 1;
            // return 1;
        }
    }
}uni;
int main() {
    ios::sync_with_stdio(false) ; cin.tie(0) ;
    cin >> n >> m;
    for(int i = 1;i <= m;i++) {
        int u , v;cin >> u >> v;
        cin >> w[i];
        Ed[i] = {u , v};
        E[u].push_back({v , i});
        G[v].push_back({u , i});
    }
    cin >> s >> l;
    for(int i = 1;i <= l;i++) {
        int x;cin >> x;
        ed[x] = 1;
    }
    dfs(s);
    memset(vis,0,sizeof(vis)) ;
    for(int i = 1;i <= n;i++) {
        if(ed[i]) dfs2(i) ;
    }
    vector<array<int,3> > v;
    ll res = 0;
    for(int i = 1;i <= m;i++) {
        // printf("%d %d %d\n",i,ok1[i],ok2[i]);
        if(ok1[i] && ok2[i]) {
            res += w[i];
            v.push_back({w[i] , Ed[i].first , Ed[i].second}) ;
        }
    }
    uni.init() ;
    sort(v.begin() , v.end()) ;
    reverse(v.begin() , v.end()) ;
    for(auto [w,a,b] : v) {
        if(uni.Merge(a,b)) res -= w;
    }
    cout << res << '\n';
}