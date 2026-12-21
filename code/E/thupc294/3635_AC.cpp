#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 7;

int n, q;

int main () {
    cin >> n;
    q = (n + 1) / 2;
    string s;
    cout << q << endl;
    for (int i = 1; i <= q; i ++) {
        cout << i << " " << i + q - 1 << endl;
    }

    cin >> s;
    int c = 0;
    for (auto x : s)
        c += x - '0';
    if (s[0] == '1') {
        cout << c << endl;
    } else {
        cout << 2 * q - c << endl;
    }
}