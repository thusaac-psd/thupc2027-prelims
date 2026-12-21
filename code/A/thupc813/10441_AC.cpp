#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    string ans;
    ans.reserve(T);
    while (T--) {
        string A, B;
        cin >> A >> B;

        int maskA = 0, maskB = 0;

        for (char c : A) {
            maskA ^= 1 << (c - 'a');
        }

        for (char c : B) {
            maskB ^= 1 << (c - 'a');
        }

        ans.push_back(maskA == maskB ? '1' : '0');
    }
    cout << ans <<endl;
    return 0;
}