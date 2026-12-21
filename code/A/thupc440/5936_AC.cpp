#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    string ans;
    while (t--) {
        string a, b;
        cin >> a >> b;
        int x = 0, y = 0;
        for (int i = 0; i < a.size(); i++)x ^= 1 << (a[i] - 'a');
        for (int i = 0; i < b.size(); i++)y ^= 1 << (b[i] - 'a');
        ans += (x == y ? '1' : '0');
    }
    cout << ans << endl;
    return 0;
}
