#include <bits/extc++.h>
using namespace std;

template <typename T>
using lim = numeric_limits<T>;
template <typename T>
using prq = priority_queue<T>;
template <typename T>
using urq = priority_queue<T, vector<T>, greater<T>>;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
ostream &operator<<(ostream &os, i128 x) {
    if (x == lim<i128>::min()) return os << "-170141183460469231731687303715884105728";
    if (x < lim<i64>::max() && x > lim<i64>::min()) return os << i64(x);
    if (x < 0) os << '-', x = -x;
    static int stk[100];
    int top = 0;
    while (x != 0) stk[top++] = x % 10, x /= 10;
    while (top--) os << stk[top];
    return os;
}
ostream &operator<<(ostream &os, u128 x) {
    if (x < lim<u64>::max()) return os << u64(x);
    static int stk[100];
    int top = 0;
    while (x != 0) stk[top++] = x % 10, x /= 10;
    while (top--) os << stk[top];
    return os;
}
#define For(i, a, b) for (int i = (a); i <= (b); i++)
#define Rof(i, a, b) for (int i = (a); i >= (b); i--)
#define Fo(i, a) for (auto i : a)
#define pb push_back
#define ob pop_back
#define fi first
#define se second
#define m0(p) memset(p, 0, sizeof(p))
#define mmx(p) memset(p, 0x3f, sizeof(p))
#define mmn(p) memset(p, 0xcf, sizeof(p))
#define sr cin
#define sw cout
#define endl '\n'

#define int i64

const int N = 200010;
i64 a[N];
int v2[N], v3[N];
int mp[1010][1010];
int tmp[1010];
int val2[1010][1010];
int val3[1010][1010];
vector<int> val[1010][1010];

void mika() {
    int n;
    sr >> n;
    i64 g = 0;
    For(i, 1, n) {
        sr >> a[i];
        g = __gcd(g, a[i]);
    }
    int mx2 = 0, mx3 = 0;
    i64 tot = 0;
    For(i, 1, n) {
        a[i] /= g;
        tot += a[i];
        v2[i] = v3[i] = 0;
        while (a[i] % 2 == 0) v2[i]++, a[i] /= 2;
        while (a[i] % 3 == 0) v3[i]++, a[i] /= 3;
        if (a[i] != 1) return sw << "No" << endl, void();
        mx2 = max(mx2, v2[i]);
        mx3 = max(mx3, v3[i]);
    }
    int v2t = 0, v3t = 0;
    while (tot % 2 == 0) v2t++, tot /= 2;
    while (tot % 3 == 0) v3t++, tot /= 3;
    if (tot != 1) return sw << "No" << endl, void();
    mx2 = max(mx2, v2t);
    mx3 = max(mx3, v3t);
    For(i, 0, mx2) tmp[i] = 0;
    For(i, 0, mx3) For(j, 0, mx2) mp[i][j] = val2[i][j] = val3[i][j] = 0, val[i][j].clear();
    For(i, 1, n) mp[v3[i]][v2[i]]++, val[v3[i]][v2[i]].pb(i);
    mp[v3t][v2t]--;
    Rof(i, mx3, 0) {
        For(j, 0, mx2) tmp[j] -= mp[i][j];
        For(j, 0, mx2 - 1) if (tmp[j] < 0) {
            val2[i][j] += (-tmp[j] + 1) / 2;
            tmp[j + 1] -= (-tmp[j] + 1) / 2;
            tmp[j] = (tmp[j] % 2 + 2) % 2;
        }
        if (tmp[mx2] < 0) return sw << "No" << endl, void();
        // For(j, 0, mx2) sw << tmp[j] << " ";
        // sw << endl;
        if (i != 0) For(j, 0, mx2) if (tmp[j]) val3[i - 1][j] += tmp[j];
        For(j, 0, mx2) tmp[j] *= 3;
    }
    // For(i, 0, mx3) {
    //     For(j, 0, mx2) sw << val2[i][j] << " ";
    //     sw << endl;
    // }
    // For(i, 0, mx3) {
    //     For(j, 0, mx2) sw << val3[i][j] << " ";
    //     sw << endl;
    // }
    sw << "Yes" << endl;
    vector<string> ans;
    For(i, 0, mx3) For(j, 0, mx2) {
        For(_, 1, val2[i][j]) {
            int a = val[i][j].back();
            val[i][j].ob();
            int b = val[i][j].back();
            val[i][j].ob();
            ans.pb("2 " + to_string(a) + " " + to_string(b));
            val[i][j + 1].pb(min(a, b));
        }
        For(_, 1, val3[i][j]) {
            int a = val[i][j].back();
            val[i][j].ob();
            int b = val[i][j].back();
            val[i][j].ob();
            int c = val[i][j].back();
            val[i][j].ob();
            ans.pb("3 " + to_string(a) + " " + to_string(b) + " " + to_string(c));
            val[i + 1][j].pb(min({a, b, c}));
        }
    }
    sw << ans.size() << endl;
    Fo(i, ans) sw << i << endl;
}

signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T;
    sr >> T;
    while (T--) mika();
    return 0;
}
