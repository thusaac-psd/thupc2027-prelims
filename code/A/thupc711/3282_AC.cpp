#include <bits/stdc++.h>
using namespace std;
void f() {
    string a, b;
    cin >> a >> b;
    int x[26] = {0}, y[26] = {0};
    for (char c : a) {
        x[c - 'a'] ^= 1;
    }
    for (char c : b) {
        y[c - 'a'] ^= 1;
    }
    for (int i = 0; i < 26; i++) {
        if (x[i] != y[i]) {
            cout << 0;
            return;
        }
    }
    cout << 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    while (t--) {
        f();
    }
    return 0;
}