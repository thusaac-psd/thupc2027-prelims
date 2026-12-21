#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pii pair<int, int>
const int N = 2e6 + 5;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n, T;
ll a[N];
ll c[N], b1[N], b2[N];
vector<int> g[N];


void dfs(int u, int f){
    ll vu = (a[u] < 0 ? -a[u] : 0);
    ll sumc = 0, x1 = -INF, x2 = -INF;
    for(auto v : g[u]){
        if(v == f) continue;

        dfs(v, u);
        sumc += c[v];
        ll p = a[v] - a[u];
        ll t1 = b1[v] + (p > 0 ? p : 0);
        ll t2 = b2[v] + (p < 0 ? p : 0);
        ll cand[2] = {t1, t2};

        for(int i = 0; i < 2; i++){
            ll x = cand[i];
            if(x >= x1){
                x2 = x1;
                x1 = x;
            }
            else if(x > x2) x2 = x;
        }
    }

    if(x1 == -INF){
        x1 = vu;
        x2 = vu;
    }
    else if(x2 == -INF){
        x2 = vu;
    }

    if(x1 < vu) x1 = vu;
    if(x2 < vu) x2 = vu;
    c[u] = sumc;
    b1[u] = x1, b2[u] = x2;
}
int main(){
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    cin >> T;
    while(T--){
        cin >> n;

        for(int i = 0; i <= n; i++){
            g[i].clear();
            c[i] = b1[i] = b2[i] = 0;
        }
        
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1, 0);
        ll t1  = b1[1] + (a[1] > 0 ? a[1] : 0);
        ll t2 = b2[1] + b1[1] + a[1];
        ll ans = c[1] + max(0ll, max(t1, t2));
        cout << ans << '\n';
    }

    return 0;
}