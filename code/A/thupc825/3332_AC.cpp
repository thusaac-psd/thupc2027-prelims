#include <bits/stdc++.h>

using std::cin, std::cout;
using std::string;

void solve() {
    string a, b;
    cin >> a >> b;
    int cA[26] = {}, cB[26] = {};
    for (char c : a) {
        cA[c - 'a']++;
    }
    for (char c : b) {
        cB[c - 'a']++;
    }
    for (int i = 0; i < 26; i++) {
        if ((cA[i] - cB[i]) % 2 != 0) {
            cout << '0';
            return;
        }
    }
    cout << '1';
}

int main() {
    int nCases;
    cin >> nCases;
    while (nCases--) {
        solve();
    }
    cout << '\n';
    return 0;
}
