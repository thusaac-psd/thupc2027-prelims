#include <bits/stdc++.h>
#define ll long long
using namespace std;
int main() {
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(0);

    auto solve = [&]() {
        string a, b;
        cin >> a >> b;
        array<int, 26>cnt{};
        for (char c : a) cnt[c - 'a'] ^= 1;
        for (char c : b) cnt[c - 'a'] ^= 1;
        for (int i = 0;i < 26;i++) {
            if(cnt[i] != 0) {
                cout << 0;
                return;
            }
        }
        cout << 1;
    };

    int oT_To;
    cin >> oT_To;
    while(oT_To--) {
        solve();
    }
    return 0;
}