#include <bits/stdc++.h>
using namespace std;
long long T;
long long pt[55];
int main() {
    cin >> T;
    string ans = "";
    while (T--) {
        string a, b;
        cin >> a >> b;
        memset(pt, 0, sizeof(pt));
        for (int i = 0; i < a.size(); i++) {
            pt[a[i] - 'a'] ^= 1;
        }
        for (int i = 0; i < b.size(); i++) {
            pt[b[i] - 'a'] ^= 1;
        }
        bool flag = true;
        for (int i = 0; i <= 25; i++) {
            if (pt[i]) {
                flag = false;
                break;
            }
        }
        if (flag)
            ans += "1";
        else
            ans += "0";
    }
    cout << ans;
    return 0;
}