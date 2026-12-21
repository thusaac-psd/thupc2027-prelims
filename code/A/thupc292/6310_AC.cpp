#include <bits/stdc++.h>
using namespace std;
int t;
string s,b;
signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> t;
    while(t--) {
        cin >> s >> b;
        if(s.size() % 2 != b.size() % 2) {
            cout<<0;
            continue;
        }bool f = 0;
        vector<int> cnts(30),cntb(30);
        for(int i = 0;i < s.size();i++) {
            cnts[s[i]-'a']++;
        }for(int i = 0;i < b.size();i++) {
            cntb[b[i]-'a']++;
        }for(int i = 0;i <= 25;i++) {
            if(abs(cnts[i] - cntb[i]) % 2 != 0) {
                f = 1;
                break;    
            }
        }if(f) cout<<0;
        else cout<<1;
    }
    return 0;
}