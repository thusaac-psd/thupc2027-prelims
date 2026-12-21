#include <bits/stdc++.h>

using namespace std;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        vector<int> c(26), b(26);
        for (auto ch : s) ++c[ch - 'a'];
        for (auto ch : t) ++b[ch - 'a'];
        bool f = 1;
        for (int i = 0; i < 26 && f; ++i) {
            if (c[i] % 2 != b[i] % 2) f = 0;
        } 
        cout << f;
    }
    return 0;
}
/*
线段树开 4 倍空间了吗？
递归函数递归了吗？
离散化 pb 了吗？
代码交对了吗，交到对应地方了吗
看清楚到底是不是多测
注意你的线段树和树状数组的范围
*/