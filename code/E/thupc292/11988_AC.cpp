#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int m = (n + 1) / 2;   // ceil(n/2)

    // 输出 m 个询问区间 [i, min(i+m-1, n)]
    cout << m << "\n";
    for (int i = 1; i <= m; ++i) {
        int l = i;
        int r = min(i + m - 1, n);
        cout << l << " " << r << "\n";
    }
    cout.flush();

    // 读入长度 m 的 01 串
    string s;
    cin >> s;

    int cnt1 = 0;
    for (char c : s) if (c == '1') ++cnt1;

    int pos;
    if (cnt1 == 0) {
        // 全 0：位置 = 2m（此时 n 为偶数，2m = n）
        pos = 2 * m;
    } else if (s[0] == '1') {
        // 前缀 1：前导 1 的个数就是位置
        int L = 0;
        while (L < m && s[L] == '1') ++L;
        pos = L;
    } else {
        // 后缀 1：后缀长度 L，位置 = 2m - L
        int L = 0;
        while (L < m && s[m - 1 - L] == '1') ++L;
        pos = 2 * m - L;
    }

    cout << pos << "\n";
    return 0;
}