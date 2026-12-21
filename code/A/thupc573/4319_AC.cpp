#include <bits/stdc++.h>
using namespace std;

int T;
int a[30], b[30];

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> T;
    while(T --) {
        string s, t;
        cin >> s >> t;
        memset(a, 0, sizeof a), memset(b, 0, sizeof b);
        for(int i = 0; i < s.size(); i ++) a[s[i] - 'a'] ++;
        for(int i = 0; i < t.size(); i ++) b[t[i] - 'a'] ++;
        bool flag = true;
        for(int i = 0; i < 26; i ++) {
            if((a[i] & 1) != (b[i] & 1)) {
                flag = false;
                break;
            }
        }
        cout << (flag == true ? '1' : '0');
    }
    cout << endl;
    return 0;
}