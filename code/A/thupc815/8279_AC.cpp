#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while(T--) {
        string sa, sb;
        cin >> sa >> sb;
        if(sa.size() % 2 != sb.size() % 2) {
            cout << 0;
            continue;
        }
        int a[26] = {0}, b[26] = {0};
        for(char c : sa) a[c - 'a']++;
        for(char c : sb) b[c - 'a']++;
        bool f = 1;
        for(int i = 0; i < 26; i++) {
            if(a[i] % 2 != b[i] % 2) {
                f = 0;
                break;
            }
        } 
        cout << (f ? 1 : 0);
    }
    return 0;
}