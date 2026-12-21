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

int main(int argc, char const *argv[]) {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int n;
    sr >> n;
    n--;
    int m = n / 2 + 1;
    int len = (n + 1) / 2;
    sw << m << endl;
    For(i, 1, m) sw << i << " " << i + len - 1 << endl;
    cout.flush();
    string str;
    sr >> str;
    int l = m, r = -1;
    For(i, 1, m) if (str[i - 1] == '1') l = min(l, i), r = max(r, i);
    if (r == -1)
        sw << n + 1 << endl;
    else if (l == 1) {
        sw << r << endl;
    } else {
        sw << l + n - m << endl;
    }
    cout.flush();
    return 0;
}
