#include <iostream>
using namespace std;
#define il inline
#define cstex constexpr
#define endl '\n'
cstex int N = 1e5, XN = N + 10;
int n, m, l, r;
int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n, m = (n + 1) >> 1, cout << m << endl, l = r = -1;
    for (int i = 1; i <= m; i++) cout << i + 1 << ' ' << min(i + m, n) << endl; cout << flush;
    for (int i = 1; i <= m; i++) { char ch; cin >> ch; if (ch == '1') { if (!~l) l = i; r = i; } }
    cout << (!~l ? 1 : l == 1 ? r + 1 : l + m) << endl;
    return 0;
}
