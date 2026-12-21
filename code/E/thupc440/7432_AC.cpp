#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << '\n';
    for (int i = 1; i <= m; i++)cout << i << ' ' << i + m - 1 << endl;
    string a;
    cin >> a;
    int cnt = 0;
    for (int i = 0; i < a.size(); i++)cnt += (a[i] == '1');
    if (a[0] == '1')cout << cnt << endl;
    else cout << 2 * m - cnt << endl;
    return 0;
}
