#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define pii pair<int,int>
#define fi first
#define se second

int n;
vi g[2000010];
pii va[2000010];
int a[2000010];
int ans;
int cost(vi& c){
    if(c.empty()) return 0;
    sort(c.begin(), c.end(), greater<int>());
    c.push_back(0);
    int res = 0;
    for(int i = 0; i < (int)c.size() - 1; i++){
        int cnt = i + 1;
        int f = (cnt <= 2 ? cnt : 2);
        res += f * (c[i] - c[i+1]);
    }
    return res;
}

void dfs(int u,int f){
    for(int v:g[u]){
        if(v==f) continue;
        dfs(v,u);
    }
    if(f) a[u] -= a[f];
}

void dfs2(int u,int f){
    if(u == 1){
        vi p,q;
        if(a[1]>0)p.push_back(a[1]);
        else if(a[1]<0)q.push_back(-a[1]);
        for(int v:g[u]){
            if(v==f)continue;
            dfs2(v,u);
            if(va[v].fi>0)p.push_back(va[v].fi);
            if(va[v].se<0)q.push_back(-va[v].se);
        }
        int sp = 0, sq = 0;
        for(int x:p) sp += x;
        for(int x:q) sq += x;
        int cp = cost(p);
        int cq = cost(q);
        ans +=cp+cq-min(sp,sq);
        return;
    }

    int mx = 0, mn = 0;
    for(int v:g[u]){
        if(v==f) continue;
        dfs2(v,u);
        mx = max(mx, va[v].fi);
        mn = min(mn, va[v].se);
    }
    int v = a[u];
    if(v > 0){
        int d = min(v, -mn);
        ans += d;
        v -= d;
        mn += d;
        mx += v;
    }else if(v < 0){
        v = -v;
        int d = min(v, mx);
        ans += d;
        v -= d;
        mx -= d;
        mn -= v;
    }
    va[u] = {mx, mn};
}

void work(){
    cin >> n;
    for(int i = 1; i <= n; i++) g[i].clear();
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans = 0;
    dfs(1, 0);
    dfs2(1, 0);
    cout << ans << "\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t = 1;
    cin >> t;
    while(t--){
        work();
    }
    return 0;
}