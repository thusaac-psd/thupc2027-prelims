#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        string a, b;
        cin >> a >> b;
        int cnt[26] = {};
        for (char c : a) {
            cnt[c - 'a']++;
        }
        for (char c : b) {
            cnt[c - 'a']++;
        }
        bool flag = true;
        for (int i = 0; i < 26; i++) {
            if (cnt[i] % 2 == 1) {
                flag = false;
                break;
            }
        }
        cout << flag;
    }
    cout << endl;
    return 0;
}