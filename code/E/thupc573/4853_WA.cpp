#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int l = (n + 1) / 2;
    cout << l << '\n';
    for(int i = 1; i <= l; i ++) {
        if(i != l) cout << i << ' ' << i + l - 1 << '\n';
        else cout << i << ' ' << i + l - 1 << endl;
    }
    string s;
    cin >> s;
    if(s[0] == '1') {
        if(s[l - 1] == '1') cout << l << endl;
        else {
            int id = 0;
            for(int i = 0; i < l; i ++) {
                if(s[i] == '0') {
                    id = i;
                    break;
                }
            }
            cout << id << endl;
        }
    }
    else {
        if(s[l - 1] == '0') cout << n << endl;
        else {
            int id = 0;
            for(int i = l - 1; i >= 0; i --) {
                if(s[i] == '0') {
                    id = i;
                    break;
                }
            }
            cout << n - (l - 1 - (id + 1)) << endl;
        }
    }
    return 0;
}