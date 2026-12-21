#include <bits/stdc++.h>

using namespace std;

namespace zcq_qwq {
    int t;

    string a, b;

    map<char, int> mp1, mp2;

    void solve() {
        cin >> a >> b;
        int n = a.size();
        int m = b.size();
        if (n % 2 != m % 2) {
            cout << 0;
            return;
        }
        mp1.clear(), mp2.clear();
        for (auto i : a) mp1[i]++;
        for (auto i : b) mp2[i]++;
        string s1, s2;
        for (auto i : mp1) {
            if (i.second % 2) s1 += i.first;
        }
        for (auto i : mp2) {
            if (i.second % 2) s2 += i.first;
        }
        if (s1 == s2) {
            cout << 1;
        } else {
            cout << 0;
        }
    }

    void main() {
        cin >> t;
        while (t--) solve();
    }
}

signed main() {
    zcq_qwq::main();
    return 0;
}