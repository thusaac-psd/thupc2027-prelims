#include <bits/stdc++.h>
using namespace std;

int T;

string a, b;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) {
        cin >> a >> b;
        int at = 0, bt = 0;
        for (auto c : a) at ^= 1 << (c ^ 96);
        for (auto c : b) bt ^= 1 << (c ^ 96);
        cout << char(48 ^ (at == bt));
    }
    return 0;
}