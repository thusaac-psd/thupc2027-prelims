#include <iostream>
#include <vector>
using namespace std;
using ll = long long;
//idealize持续保持备战ICPC Created in 2026-12-13 11:15:53
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll t;
    cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        vector<ll> aa(26), bb(26);
        for (ll i = 0; i < a.size(); i++) {
            aa[a[i] - 'a']++;
        }
        for (ll i = 0; i < b.size(); i++) {
            bb[b[i] - 'a']++;
        }
        bool pas = true;
        for (ll i = 0; i < 26; i++) {
            if ((aa[i]&1)!=(bb[i]&1)) {
                pas = false;
                break;
            }
        }
        if (pas) {
            cout << "1";
        } else {
            cout << "0";
        }
    }
}
