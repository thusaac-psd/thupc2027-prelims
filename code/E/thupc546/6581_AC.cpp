#include <bits/stdc++.h>

#define lf(x) fixed << setprecision(x)
#define popcount(x) __builtin_popcount(x)

using namespace std;

#define ca const auto
using ci = const int;
using cll = const long long;
using ll = long long;
using ull = unsigned long long;
using pii = pair <int,int>;

ci N = -5 + 5;
ci inf = 0x7f7f7f7f;
cll LLinf = 1e18;
ci mod = 998244353;
const double eps = 1e-5;

namespace qwq {

template <typename T>
inline void cmax(T& x,const T& y) {if(y > x) x = y;}

template <typename T>
inline void cmin(T& x,const T& y) {if(y < x) x = y;}

int n;

string s;

inline void Main() {
    cin >> n;
    int n0 = n;
    if(!(n & 1)) n--;
    int m = n / 2 + 1;
    cout << m << "\n";
    for(int i = 1;i <= n / 2 + 1;i++) {
        cout << i << " " << i + n / 2 << "\n";
    }
    cout.flush();
    cin >> s;
    s = " " + s;
    int cnt = 0;
    for(int i = 1;i <= m;i++) cnt += (s[i] == '1');
    if(cnt == m) {
        cout << m;
        cout.flush();
        return ;
    }
    for(int i = 1;i <= n;i++) {
        if(i < m) {
            if(s[i] == '1' && s[i + 1] == '0') {
                cout << i;
                cout.flush();
                return ;
            }
        } else {
            if(s[i - m + 1] == '1') {
                cout << i;
                cout.flush();
                return ;
            }
        }
    }
    cout << n0;
    cout.flush();
}

};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    qwq::Main();
    return 0;
}