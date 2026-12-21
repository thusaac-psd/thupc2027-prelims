#include <bits/stdc++.h>
using namespace std;
void solve() {
    int buc_a[200] = {}, buc_b[200] = {};
    string a, b;
    cin >> a >> b;
    for (char c: a) buc_a[c]++;
    for (char c: b) buc_b[c]++;
    for (char c = 'a'; c <= 'z'; c++) if ((buc_a[c] - buc_b[c] + 10000000) & 1) { cout << 0; return; }
    cout << 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}