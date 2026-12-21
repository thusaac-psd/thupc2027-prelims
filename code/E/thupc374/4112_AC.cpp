// MagicDark
#include <bits/stdc++.h>
#define debug cerr << "\33[32m[" << __LINE__ << "]\33[m "
#define SZ(x) ((int) x.size() - 1)
#define all(x) x.begin(), x.end()
#define ms(x, y) memset(x, y, sizeof x)
#define F(i, x, y) for (int i = (x); i <= (y); i++)
#define DF(i, x, y) for (int i = (x); i >= (y); i--)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
template <typename T> T& chkmax(T& x, T y) {return x = max(x, y);}
template <typename T> T& chkmin(T& x, T y) {return x = min(x, y);}
template <typename T> T& read(T &x) {
    x = 0; int f = 1; char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
    return x *= f;
}
const int N = 1e5 + 10;
int n;
signed main() {
    cin >> n;
    int m = n / 2, ss = (n + 1) / 2;
    cout << ss << '\n';
    vector <pair <int, int>> aa;
    aa.emplace_back(1, m);
    F(i, 1, m - 1) aa.emplace_back(m - i + 1, m + i);
    if (n % 2) {
        aa.emplace_back(2, n - 1);
    }
    assert(aa.size() == (n + 1) / 2);
    for (auto [l, r]: aa) cout << l << ' ' << r << '\n';
    string st; cin >> st;
    int t = st[0] - '0';
    // DF(i, )
    int ans = -1;
    if (n % 2) {
        if (st.back() == '0') {
            if (t == 1) ans = 1;
            else ans = n;
        } else {
            if (t == 1) ans = 2;
            else ans = n - 1;
        }
        DF(i, SZ(st) - 1, 1) {
            if (st[i] == '1') {
                if (t == 1) ans = m - i + 1;
                else ans = m + i;
            }
        }
    } else {
        if (t == 1) ans = 1;
        else ans = n;
        DF(i, SZ(st), 1) {
            if (st[i] == '1') {
                if (t == 1) ans = m - i + 1;
                else ans = m + i;
            }
        }
    }
    cout << ans;
    return 0;
}
/* why?
*/