#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1; i <= m; ++i) {
        int l = i;
        int r = min(i + m - 1, n);
        cout << l << " " << r << endl;
    }
    cout.flush();
    string A;
    cin >> A;
    int k = count(A.begin(), A.end(), '1');
    int p;
    if (k == 0) {
        p = n;
    } else if (A[0] == '1') {
        p = k;
    } else {
        p = 2 * m - k;
    }
    cout << p << endl;
    cout.flush();
    return 0;
}