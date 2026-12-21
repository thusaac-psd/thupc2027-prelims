//Date: 2026-12-13 13:59:06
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
const int N = 6e5 + 5, inf = 1e18l;
int n, m, f[N], ans; vector<pair<int, pii>> e;
int find(int x) {return x == f[x] ? x : f[x] = find(f[x]);}
void MAIN() {
    cin >> n >> m; rep(i, 1, m) {int u, v, w; cin >> u >> v >> w; e.P(w, pii{u, v + n});}
    int s, k; cin >> s >> k; e.P(0, pii{n * 2 + 1, s + n}); 
    rep(i, 1, k) cin >> s, e.P(inf, pii{s, n * 2 + 2});
    sort(all(e)), reverse(all(e)); rep(i, 1, n * 2 + 2) f[i] = i;
    rep(i, 1, n) f[i] = i + n;
    for(auto [w, A] : e) {
        auto [u, v] = A;
        if(find(u) != find(v)) f[f[u]] = f[v];
        else ans += w;
    }
    cout << ans << '\n';
}
}
bool MED;
signed main() {
    // freopen(".in", "r", stdin); freopen(".out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int T = 1; while(T--) SOLVER::MAIN();
    cerr << (&MBE - &MED) / 1024 << " KB, " << 1000 * clock() / CLOCKS_PER_SEC << " ms\n";
    return 0;
}