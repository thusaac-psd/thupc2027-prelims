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
template <typename T> T& chkmax(T &x, T y) {return x = max(x, y);}
template <typename T> T& chkmin(T &x, T y) {return x = min(x, y);}
template <typename T> T& read(T &x) {
    x = 0; int f = 1; char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
    return x *= f;
}
void zhk() {
    string a, b; cin >> a >> b;
    if (a.size() % 2 != b.size() % 2) {
        cout << 0;
        return;
    }
    map <char, int> mpa, mpb;
    for (char i: a) mpa[i]++;
    for (char i: b) mpa[i]++;
    F(i, 'a', 'z')
        if (mpa[i] % 2 != mpb[i] % 2) {
            cout << 0;
            return;
        }
    cout << 1;
}
signed main() {
    int _ = 1;
    cin >> _;
    while (_--) zhk();
    return 0;
}
/* why?
*/