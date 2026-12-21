#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;
using vii = vector<vi>;
using vll = vector<vl>;
using i2 = array<int, 2>;
using vi2 = vector<i2>;
using vii2 = vector<vi2>;

void solve() {
    int n;
    cin >> n;
    int len = n / 2;
    cout << n - len << "\n";
    for(int i = 1; i <= n - len; i ++) {
        cout << i << " " << i + len - 1 << '\n';
    }
    cout.flush();
    string s;
    cin >> s;
    s = " " + s;
    vi ct(n + 3);
    int flag = 0;
    int l = n, r = 0;
    for(int i = 1; i <= n - len; i ++) {
        if(s[i] == '1') {
            flag = 1;
            l = min(l, i);
            r = max(r, i);
        }
    }
    if(! flag) {
        cout << n << '\n';
        return;
    }
    if(l == 1) {
        cout << r << '\n';
        return;
    } else {
        cout << l + len - 1 << '\n';
        return;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    while(T --) {
        solve();
    }
    return 0;
}