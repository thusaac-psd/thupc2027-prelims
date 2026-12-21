#include<bits/stdc++.h>
#define rep(i, a, b) for(int i = (a); i <= (b); i ++ )
#define repf(i, a, b) for(int i = (a); i >= (b); i -- )
typedef long long ll;
typedef unsigned long long ull;
using namespace std;
const int N = 2e6 + 10;
int a[N]; vector<int> v[N]; ll f[N];
ll ans;
void dfs(int u, int fa)
{
    f[u] = abs(a[u]); ans = max(ans, 2*f[u]);
    for(auto x : v[u]) if(x != fa)
    {
        dfs(x, u);
        ll res = f[x] + abs(a[u] - a[x]);
        ans = max(ans, res + f[u]);
        f[u] = max(f[u], res);
    }
}
void solve()
{
    ans = 0;
    int n; cin >> n;
    rep(i, 1, n) cin >> a[i], v[i].clear();
    rep(i, 1, n - 1)
    {
        int x, y; cin >> x >> y; v[x].push_back(y); v[y].push_back(x);
    }
    dfs(1, 0); cout << ans / 2 << '\n';
}
int main()      
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int t; cin >> t; while(t -- ) solve();
    return 0;
}