//Date: 2026-12-13 11:05:43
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
const int N = 1e5 + 5;
string s, t; int cnt[105];
void MAIN() {
    rep(i, 0, 25) cnt[i] = 0;
    cin >> s >> t; int n = s.length(), m = t.length();
    rep(i, 0, n - 1) cnt[s[i] - 'a']++; rep(i, 0, m - 1) cnt[t[i] - 'a']++;
    int fl = 1; rep(i, 0, 25) fl &= cnt[i] % 2 == 0;
    cout << fl;
}
}
bool MED;
signed main() {
    // freopen(".in", "r", stdin); freopen(".out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int T = 1; cin >> T; while(T--) SOLVER::MAIN();
    cout << endl;
    cerr << (&MBE - &MED) / 1024 << " KB, " << 1000 * clock() / CLOCKS_PER_SEC << " ms\n";
    return 0;
}