#include <bits/stdc++.h>
using namespace std;
#define FILE(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout)
#define ll long long
#define ld long double
#define il inline
#define pii pair <int, int>
#define fi first
#define se second
#define ls (p << 1)
#define rs (p << 1 | 1)
#define pb push_back
#define popc __builtin_popcount
#define inf 1000000000
#define INF 1000000000000000000
const int N = 3e5 + 5;
int n, m, c, C, k, s, U[N], V[N], W[N], w[N]; bool o[N];
vector <int> g[N]; ll sum = 0;
queue <int> q;
int main()
{
    // FILE("");
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> U[i] >> V[i] >> W[i], g[V[i]].pb(U[i]);
    cin >> s >> k;
    for (int i = 1, x; i <= k; i++) cin >> x, q.push(x), o[x] = 1;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (!o[v]) o[v] = 1, q.push(v), C++;
    }
    for (int i = 1; i <= m; i++) if (o[V[i]]) w[++c] = W[i], sum += W[i];
    sort(w + 1, w + c + 1);
    for (int i = c; i > c - C; i--) sum -= w[i]; cout << sum << "\n";
    return 0;
}