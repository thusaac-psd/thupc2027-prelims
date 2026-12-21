#include <bits/stdc++.h>
using namespace std;

namespace Solution {
    void Solve() {
        int n;
        cin >> n;
        int m = (n+1)/2;
        cout << m << endl;

        for (int i = 1; i <= m; i++) cout << i << ' ' << i+m-1 << endl;
        cout.flush();

        string S;
        cin >> S;

        int cnt = 0, ans;
        for (char c : S) if (c == '1') cnt++;
        if (S[0] == '1') ans = cnt;
        else ans = 2*m-cnt;
        cout << ans << endl;
        cout.flush();
    }
}

int main() {
    Solution :: Solve();
}