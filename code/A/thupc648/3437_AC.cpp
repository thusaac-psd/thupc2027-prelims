#include<bits/stdc++.h>
using namespace std;
int T;
int a[26], b[26];
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> T;
    for(int i = 1; i <= T; i++) {
        string s1, s2;
        cin >> s1 >> s2;
        for(char c : s1) {
            a[c - 'a'] ^= 1;
        }
        for(char c : s2) {
            b[c - 'a'] ^= 1;
        }
        bool same = true;
        for(int j = 0; j < 26; j++) {
            if(a[j] != b[j]) {
                same = false;
                break;
            }
        }
        cout << (int)(same);
        memset(a, 0, sizeof(a));
        memset(b, 0, sizeof(b));
    }
}