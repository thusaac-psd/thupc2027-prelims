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
string t;

vector <int> vec;
inline bool sol(string s) {
    vec.clear();
    s = " " + s;
    t.clear();
    t.resize(n,'0');
    t = " " + t;
    bool flg0 = 0;
    int cnt1 = 0;
    for(int i = 1;i <= n;i++) {
        if(i == n) {
            if(s[i] == '1') {
                if(i > 1 && s[i - 1] == '1' && t[i - 1] == '0') {
                    if(i > 2 && s[i - 2] == '1' && t[i - 2] == '0') {
                        t[i - 1] = '1',t[i - 2] = '1',t[i] = '1';
                        vec.emplace_back(i - 1);
                    } else {
                        t[i - 1] = '1',t[i] = '1';
                        vec.emplace_back(i);
                    }
                } else if(i > 1 && s[i - 1] == '1' && t[i - 1] == '1') {
                    vec.emplace_back(i - 1);
                } else if(i > 3 && s[i - 1] == '0' && s[i - 2] == '0' && s[i - 3] == '0') {
                    t[i - 1] = '0',t[i - 2] = '0',t[i - 3] = '0',t[i] = '1';
                    vec.emplace_back(i);
                    vec.emplace_back(i - 2);
                    vec.emplace_back(i - 2);
                } else return 0;
            } else return vec.size() <= n - 1;
        } else if(s[i] == '1') {
            if(s[i + 1] == '1') {
                if(i > 2 && s[i - 1] == '1' && s[i - 2] == '1' && t[i - 1] == '0' && t[i - 2] == '0') {
                    t[i - 1] = '1',t[i - 2] = '1',t[i] = '1';
                    vec.emplace_back(i - 1);
                }
                continue;
            } else if(i > 1 && s[i - 1] == '1' && t[i - 1] == '0') {
                if(i > 2 && s[i - 2] == '1' && t[i - 2] == '0') {
                    t[i - 1] = '1',t[i - 2] = '1',t[i] = '1';
                    vec.emplace_back(i - 1);
                } else {
                    // 11
                    if(flg0) {
                        if(i + 3 <= n) {
                            t[i - 1] = '1',t[i] = '1';
                            vec.emplace_back(i);
                            vec.emplace_back(i + 1);
                            vec.emplace_back(i + 1);
                            vec.emplace_back(i + 2);
                        } else return 0;
                    } else {
                        t[i - 1] = '1',t[i] = '1';
                        vec.emplace_back(i - 1);
                    }
                }
            } else if(i > 1 && s[i - 1] == '1' && t[i - 1] == '1') {
                vec.emplace_back(i - 1);
            } else if(i + 2 <= n) {
                t[i] = '1';
                vec.emplace_back(i + 1);
                vec.emplace_back(i + 2);
            } else if(i > 3 && s[i - 1] == '0' && s[i - 2] == '0' && s[i - 3] == '0') {
                t[i - 1] = '0',t[i - 2] = '0',t[i - 3] = '0',t[i] = '1';
                vec.emplace_back(i);
                vec.emplace_back(i - 2);
                vec.emplace_back(i - 2);
            } else return 0;
        } else {
            t[i] = '0';
            flg0 = 1;
        }
    }
    return vec.size() <= n - 1;
}

inline void solve() {
    cin >> n;
    cin >> s;
    if(n == 1 && s[0] == '1') {
        cout << "1\n1\n";
        return ;
    }
    if(sol(s)) {
        cout << vec.size() << "\n";
        for(ca &c : vec) cout << c << " ";
        cout << "\n";
        return ;
    }
    reverse(s.begin(),s.end());
    if(sol(s)) {
        cout << vec.size() << "\n";
        for(ca &c : vec) cout << n - c + 1 << " ";
        cout << "\n";
        return ;
    }
    cout << "-1\n";
}

inline void Main() {
    int t;
    cin >> t;
    while(t--) solve();
}

};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    qwq::Main();
    return 0;
}