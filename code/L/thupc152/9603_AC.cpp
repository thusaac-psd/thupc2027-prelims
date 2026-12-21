#include<bits/stdc++.h>
#define rep(i, a, b) for(int i = (a); i <= (b); i ++ )
#define repf(i, a, b) for(int i = (a); i >= (b); i -- )
typedef long long ll;
typedef unsigned long long ull;
using namespace std;
const int N = 2e3 + 10;
const int P = 1e9 + 7;
vector<int> v[N]; int a[N];
ll ans; int root; int k;
ll pw2[N];
void DFS(int u, int fa, int dep)
{
    if(u > root && abs(a[u] - a[root]) == dep + k) 
    {
        //cout << u << ' ' << root << '\n';
        ans ++;
    }
    for(auto x : v[u]) if(x != fa) DFS(x, u, dep + 1);
}
void DFS(int u, int fa, int dep, int cnt)
{
    bool F = (a[u] - a[root] == dep && u != root);
    if(F) ans = (ans + pw2[cnt]) % P;
    for(int x : v[u]) if(x != fa) DFS(x, u, dep + 1, cnt + F);
}
ll inv[N];
ll qmi(ll x, ll y)
{
    ll res = 1;
    while(y)
    {
        if(y & 1) res = res * x % P;
        y >>= 1; x = x * x % P; 
    }
    return res;
}
int d; ll f[N], cnt[N], vis[N];
void dfs(int u, int fa, int dep)
{
    vis[dep] = u; cnt[u] = f[u] = 0;
    if(dep >= 2*d && a[u] - a[root] == dep + k)
    {
        if(dep>2*d||u>root) cnt[vis[dep - d + 1]] ++;
    }
    for(auto x : v[u]) if(x != fa) dfs(x, u, dep + 1);
    if(dep >= d)
    {
        ll C = 1;
        for(auto x : v[u]) if(x != fa) C = C*(1+cnt[x])%P;
        ll res = (C - 1 + P) % P;
        for(auto x : v[u]) if(x != fa)
        {
            res = (res + f[x] * C % P * inv[1 + cnt[x]]) % P;
        }
        f[u] = res; if(dep == d) ans = (ans + f[u]) % P;
    }
}
void solve()
{
    int n; cin >> n >> k; rep(i, 1, n) v[i].clear();
    pw2[0] = 1; rep(i, 1, n) pw2[i] = pw2[i - 1] * 2 % P, inv[i] = qmi(i, P - 2),f[i]=vis[i]=cnt[i]=0;
    rep(i, 1, n - 1)
    {
        int x, y; cin >> x >> y; v[x].push_back(y); v[y].push_back(x);
    }
    rep(i, 1, n) cin >> a[i];
    ans = n;
    if(k > 0 || (k & 1))
    {
        rep(i, 1, n)
        {
            //cout << i << '\n';
            root = i; DFS(i, 0, 0);
        }
    }
    else if(k == 0)
    {
        rep(i, 1, n)
        {
            root = i; DFS(i, 0, 0, 0);
        }
    }
    else
    {
        d = -k / 2;
        if(2*d < n)
        {
            rep(i, 1, n) 
            {
                root = i; dfs(i, 0, 0);
            }
        }
    }
    cout << ans << '\n';
}
int main()      
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int t; cin >> t; while(t -- ) solve();
    return 0;
}