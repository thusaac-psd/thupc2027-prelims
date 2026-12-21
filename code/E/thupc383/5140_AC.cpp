#include <bits/stdc++.h>
using namespace std;
int n;
int m, len;
int L[100010], R[100010];
int ar[100010]; // 标记一个位置是否被禁用
int main() {
    cin >> n;

    m = (n + 1) >> 1, len = n >> 1;
    for (int i = 1; i <= m; i++) L[i] = i, R[i] = i + len - 1;

    cout << m << endl;
    for (int i = 1; i <= m; i++) cout << L[i] << ' ' << R[i] << endl;

    string s;
    cin >> s;
    for (int i = 1; i <= m; i++) {
        if (s[i - 1] == '0') {
            ar[L[i]]++;
            ar[R[i] + 1]--;
        } else {
            ar[1]++, ar[L[i]]--;
            ar[R[i] + 1]++, ar[n + 1]--;
        }
    }
    for (int i = 1, c = 0; i <= n; i++) {
        c += ar[i];
        if (!c) {
            cout << i << endl;
            return 0;
        }
    }
    return 0;
}