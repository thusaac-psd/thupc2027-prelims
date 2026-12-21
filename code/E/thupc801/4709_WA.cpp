#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
using db = double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << n << endl;
    for (int i = 1; i <= n; ++i) {
        cout << i << ' ' << i << endl;
    }
    string a;
    cin >> a;
    for (int i = 1; i <= n; ++i) {
        if (a[i - 1] == '1') {
            cout << i << endl;
            return 0;
        }
    }
}