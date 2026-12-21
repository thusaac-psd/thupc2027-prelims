#include <bits/stdc++.h>
using namespace std;
mt19937 Rand(665431);
#define int long long
#define endl '\n'

const int N = 5e5 + 10;

int n,ans;
int a[N],b[N];
vector <int> g[N];

void dfs (int u,int f){
    b[u] = a[u] - a[f];
    for (auto v : g[u])
        if (v != f) dfs(v,u);
}
void dfs2 (int u,int f,int c1,int c2){
    if (b[u] >= 0){
        if (c2 >= b[u]) c2 -= b[u];
        else{
            int d = b[u] - c2;
            ans += d; c1 += d; c2 = 0;
        }
    }else{
        b[u] = -b[u];
        if (c1 >= b[u]) c1 -= b[u];
        else{
            int d = b[u] - c1;
            ans += d; c2 += d; c1 = 0;
        }
    }
    for (auto v : g[u])
        if (v != f) dfs2(v,u,c1,c2);
}
void solve(){
    cin >> n;
    for (int i = 1 ; i <= n ; i++) cin >> a[i],g[i].clear();
    for (int i = 1 ; i < n ; i++){
        int u,v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    ans = 0;
    dfs2(1,0,0,0);
    cout << ans << endl;
}
signed main(){
    freopen("test.in","r",stdin);
    freopen("test.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int T = 1; cin >> T;
    while (T--) solve();
    return 0;
}