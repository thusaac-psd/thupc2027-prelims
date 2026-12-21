// Author: lzm0107

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> intervals((n + 1) / 2);
    if (n % 2 == 0) {
        int len = n / 2;
        for (int i = 0; i < (int)intervals.size(); i++) {
            intervals[i].first = 2 + i;
            intervals[i].second = 2 + i + len - 1;
        }
    } else {
        int len = n / 2;
        for (int i = 0; i < (int)intervals.size() - 1; i++) {
            intervals[i].first = 2 + i;
            intervals[i].second = 2 + i + len - 1;
        }
        intervals.back().first = intervals.back().second = n;
    }
    int m = intervals.size();
    cout << m << '\n';
    for (auto [l, r] : intervals) {
        cout << l << ' ' << r << '\n';
    }
    cout << flush;
    string A;
    cin >> A;
    if (n % 2 == 0) {
        if (A == string(m, '0')) { cout << 1 << '\n'; }
        else {
            if (A[0] == '0') {
                int ans = m + 1;
                for (int i = 0; i < m; i++) {
                    if (A[i] == '0') { ans++; }
                    else { break; }
                }
                cout << ans << '\n';
            } else {
                int ans = 2;
                for (int i = 1; i < m; i++) {
                    if (A[i] == '1') { ans++; }
                    else { break; }
                }
                cout << ans << '\n';
            }
        }
    } else {
        if (A.back() == '1') {
            cout << n << '\n';
        } else if (A == string(m, '0')) {
            cout << 1 << '\n';
        } else {
            if (A[0] == '0') {
                int ans = m;
                for (int i = 0; i < m - 1; i++) {
                    if (A[i] == '0') { ans++; }
                    else { break; }
                }
                cout << ans << '\n';
            } else {
                int ans = 2;
                for (int i = 1; i < m - 1; i++) {
                    if (A[i] == '1') { ans++; }
                    else { break; }
                }
                cout << ans << '\n';
            }
        }
    }
    return 0;
}