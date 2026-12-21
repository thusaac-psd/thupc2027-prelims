// MagicDark
#include <bits/stdc++.h>
#define int long long
#define debug cerr << "\33[32m[" << __LINE__ << "]\33[m "
#define SZ(x) ((int) x.size() - 1)
#define all(x) x.begin(), x.end()
#define ms(x, y) memset(x, y, sizeof x)
#define F(i, x, y) for (int i = (x); i <= (y); i++)
#define DF(i, x, y) for (int i = (x); i >= (y); i--)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
template <typename T> T& chkmax(T &x, T y) {return x = max(x, y);}
template <typename T> T& chkmin(T &x, T y) {return x = min(x, y);}
template <typename T> T& read(T &x) {
    x = 0; int f = 1; char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
    return x *= f;
}
const int N = 2e6 + 10;
int n, a[N];
ll w1[N], w2[N], ans;
vector <int> v[N];
void dfs(int x, int fa) {
    ll s1 = 0, s2 = 0, mx1 = 0, mx2 = 0, mt1 = 0, mt2 = 0;
    for (int i: v[x])
        if (i != fa) {
            dfs(i, x);
            s1 += w1[i];
            s2 += w2[i];
            // chkmax(mx1, w1[i]);
            // chkmax(mx2, w2[i]);
            if (w1[i] > mx1) mt1 = mx1, mx1 = w1[i];
            else chkmax(mt1, w1[i]);
            if (w2[i] > mx2) mt2 = mx2, mx2 = w2[i];
            else chkmax(mt2, w2[i]);
        }
    ans -= s1 - mx1;
    ans -= s2 - mx2;
    bool ff = false;
    ll t = a[x] + mt1 - mt2;
    if (t > 0) {
        ff = true;
        t *= -1;
        swap(s1, s2);
        swap(mx1, mx2);
        swap(mt1, mt2);
    }
    if (t + mx1 - mt1 < 0) {
        ans += -(t + mx1 - mt1);
        w1[x] = mx1 + (-(t + mx1 - mt1));
        w2[x] = mt2;
    } else {
        mt1 += -t;
        ll k = min(mx1 - mt1, mx2 - mt2);
        w1[x] = mt1 + k;
        w2[x] = mt2 + k;
    }
    // ans -= min(w1[x], min(s1 / 2, s1 - mx1));
    // ans -= min(w2[x], min(s2 / 2, s2 - mx2));
    // ll t1 = min(s1 / 2, s1 - mx1) - min(w1[x], min(s1 / 2, s1 - mx1));
    // ll t2 = min(s2 / 2, s2 - mx2) - min(w2[x], min(s2 / 2, s2 - mx2));
    // debug << t1 << " " << t2 << endl;
    // w1[x] += t1 + t2;
    // w2[x] += t1 + t2;
    if (ff) swap(w1[x], w2[x]);
    // debug << x << " " << w1[x] << " " << w2[x] << endl;
}
void zhk() {
    ans = 0;
    read(n);
    F(i, 1, n) {
        v[i].clear();
        w1[i] = w2[i] = 0;
    }
    F(i, 1, n) read(a[i]);
    F(i, 2, n) {
        int x, y; read(x), read(y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << ans << '\n';
}
signed main() {
    int _ = 1;
    read(_);
    while (_--) zhk();
    return 0;
}
/* why?
*/