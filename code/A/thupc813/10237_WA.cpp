#include <bits/stdc++.h>
using namespace std;

string get_core(const string &s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r && s[l] == s[r]) {
        l++;
        r--;
    }
    return s.substr(l, r - l + 1);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    string ans;
    ans.reserve(T);
    while (T--) {
        string a, b;
        cin >> a >> b;
        if (get_core(a) == get_core(b)) ans += '1';
        else ans += '0';
    }
    cout << ans << '\n';
    return 0;
}