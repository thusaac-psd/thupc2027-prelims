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
    string s, t;
    cin >> s >> t;
    vi ct(26), cs(26);
    for(const char &c : s) {
        cs[c - 'a'] ++;
    }
    for(const char &c : t) {
        ct[c - 'a'] ++;
    }
    for(int i = 0; i < 26; i ++) {
        if(abs(ct[i] - cs[i]) & 1) {
            cout << "0";
            return;
        }
    }
    cout << "1";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    cin >> T;
    while(T --) {
        solve();
    }
    return 0;
}