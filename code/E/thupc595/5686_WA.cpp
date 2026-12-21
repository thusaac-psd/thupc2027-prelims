#include <iostream>
using namespace std;
using ll = long long;
//idealize持续保持备战ICPC Created in 2026-12-13 11:27:24
int main() {
    ll n;
    cin >> n;
    cout << n / 2 << '\n';
    ll nn = (n - 1) / 2;
    cout << 1 << ' ' << n/2 << endl;
    ll l = 2, r = n - 1;
    while (l <= r) {
        cout << l << ' ' << r << endl;
        l++;
        r--;
    }
    string s;
    cin >> s;
    ll ans = 1;
    if (s[0] == '1') {
        for (ll i = 1; i <= nn; i++) {
            if (s[i] == '0') break;
            ans++;
        }
        cout << ans << endl;
    } else {
        ans = n;
        for (ll i = 1; i <= nn; i++) {
            if (s[i] == '0') break;
            ans--;
        }
        cout << ans << endl;
    }
}
