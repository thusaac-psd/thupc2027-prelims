#include<bits/stdc++.h>
using namespace std;

void solve() {
    string s, t;
    cin >> s >> t;
    vector<int> cnt1(26), cnt2(26);
    for(auto c : s) cnt1[c - 'a']++;
    for(auto c : t) cnt2[c - 'a']++;
    bool f = 1;
    for(int i = 0; i < 26; i++) {
        if(cnt1[i] % 2 != cnt2[i] % 2) {
            f = 0;
            break;
        }
    }
    cout << f;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while(T--) solve();
    return 0;
}
