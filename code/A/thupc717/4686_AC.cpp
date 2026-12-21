#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; string A, B, ans;
    cin >> T; ans.reserve(T);
    while (T--) {
        cin >> A >> B;
        int x = 0, y = 0;
        for (char c : A) x ^= 1 << (c - 'a');
        for (char c : B) y ^= 1 << (c - 'a');
        ans += (x == y ? '1' : '0');
    }
    cout << ans << '\n';
}