#include<bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    cout << (n + 1) / 2 << endl;
    for(int i = 1; i <= (n + 1) / 2; i++) cout << i << ' ' << i + (n + 1) / 2 - 1 << endl;
    string s;
    cin >> s;
    if(count(s.begin(), s.end(), '1') == (n + 1) / 2) cout << (n + 1) / 2 << '\n';
    else {
        for(int i = 0; i < s.size(); i++) {
            if(i && s[i] != s[i - 1]) {
                if(s[i] == '1') cout << i + (n + 1) / 2 << endl;
                else cout << i << endl;
                return ;
            }
        }
        cout << n << endl;
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    while(T--) solve();
    return 0;
}
