
#include<bits/stdc++.h>
using namespace std;
void solve() {
    int t;
    cin >> t;
    string res="";
    while (t--) {
        int cnt_a[26] = {};
        int cnt_b[26] = {};
        string a,b;
        cin >> a >> b;
        for (int i = 0; i < (int)a.size(); i++) {
            cnt_a[a[i] - 'a'] = (cnt_a[a[i] - 'a'] + 1) % 2;
        }
        for (int i = 0; i < (int)b.size(); i++) {
            cnt_b[b[i] - 'a'] = (cnt_b[b[i] - 'a'] + 1) % 2;
        }
        bool flag = true;
        for (int i = 0; i < 26; i++) {
            if (cnt_a[i] != cnt_b[i]) {
                flag = false;
                break;
            }
        }
        if (flag) res += '1';
        else res += '0';
    }
    cout << res << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}