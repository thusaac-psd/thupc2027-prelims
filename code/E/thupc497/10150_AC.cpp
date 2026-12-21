#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1 ; i <= m ; i++) {
        cout << i << " " << i + m - 1 << endl;
    }
    string res;
    cin >> res;
    int cnt = count(begin(res), end(res), '1');
    cout << (res[0] == '1' ? cnt : 2 * m - cnt) << endl;
    return 0;
}