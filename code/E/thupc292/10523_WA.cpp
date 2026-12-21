#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // 特判 n = 1
    if (n == 1) {
        cout << 1 << "\n";
        return 0;
    }

    // M = 最小的 2 的幂 >= n
    int M = 1;
    while (M < n) M <<= 1;
    int m = M / 2;

    // 输出 m 个询问区间 [i, m+i-1], i = 1..m
    cout << m << "\n";
    for (int i = 1; i <= m; ++i) {
        cout << i << " " << (m + i - 1) << "\n";
    }
    cout.flush();

    // 读入长度 m 的 01 串
    string s;
    cin >> s;

    int pos = -1;
    int cnt1 = 0;
    for (char c : s) if (c == '1') ++cnt1;

    if (cnt1 == 0) {
        // 全 0：位置 = 2m = M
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