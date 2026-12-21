//Date: 2026-12-13 11:38:44
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define CLEAR(a, v) memset(a, (v), sizeof(a))
#define pii pair<int, int>
#define fi first
#define se second
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define all(a) a.begin(), a.end()
// char buf[1 << 20], *p1, *p2;
// #define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1++)
// inline int rd() {
//     int s = 0, m = 0; char ch = getchar();
//     while(!isdigit(ch)) {if(ch == '-') m = 1; ch = getchar();}
//     while(isdigit(ch)) s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar();
//     return m ? -s : s;
// }
bool MBE;
namespace SOLVER {
const int N = 2e6 + 5;
int n, a[N], d[N]; vector<int> g[N];
void dfs(int u, int p) {
    d[u] = d[p] + abs(a[u] - a[p]);
    for(int v : g[u]) if(v != p) dfs(v, u);
}
void MAIN() {
    cin >> n; rep(i, 1, n) cin >> a[i], g[i].clear();
    rep(i, 1, n - 1) {int u, v; cin >> u >> v; g[u].P(v), g[v].P(u);} 
    dfs(1, 0); int x = 1, y = 1;
    rep(i, 1, n) if((d[i] + abs(a[i])) > (d[x] + abs(a[x]))) x = i;
    dfs(x, 0);
    rep(i, 1, n) if((d[i] + abs(a[i])) > (d[y] + abs(a[y]))) y = i;
    cout << (d[y] + abs(a[y])) / 2 << '\n';
}
}
bool MED;
signed main() {
    // freopen(".in", "r", stdin); freopen(".out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int T = 1; cin >> T; while(T--) SOLVER::MAIN();
    cerr << (&MBE - &MED) / 1024 << " KB, " << 1000 * clock() / CLOCKS_PER_SEC << " ms\n";
    return 0;
}