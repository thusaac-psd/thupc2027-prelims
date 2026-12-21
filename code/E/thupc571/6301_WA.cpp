#include <bits/stdc++.h>
using namespace std;

pair<int, int> intervals[(int)1e5 + 5];

string s;

signed main() {
    int n;
    cin >> n;
    intervals[1] = {1, 2};
    for (int i = 1; i <= (n - 1) / 2; i++) {
        intervals[i + 1].first = i * 2;
        intervals[i + 1].second = i * 2 + 2;
    }
    intervals[(n + 1) / 2].second--;
    cout << (n + 1) / 2 << endl;
    for (int i = 1; i <= (n + 1) / 2; i++) {
        cout << intervals[i].first << ' ' << intervals[i].second << endl;
    }
    cin >> s;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '1') {
            int res = i * 2 + 1 + (s[i + 1] == '1');
            cout << res << endl;
            fflush(stdout);
            return 0;
        }
    }
}