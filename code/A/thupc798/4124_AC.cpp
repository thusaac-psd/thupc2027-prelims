#include<bits/stdc++.h>
using namespace std;
string s1, s2;
int cnt1[26], cnt2[26];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--) {
        memset(cnt1, 0, sizeof(cnt1)), memset(cnt2, 0, sizeof(cnt2));
        cin >> s1 >> s2;
        for(int i = s1.size() - 1; ~i; --i) ++cnt1[s1[i] - 'a'];
        for(int i = s2.size() - 1; ~i; --i) ++cnt2[s2[i] - 'a'];
        bool ans = 1;
        for(int i = 25; ~i; --i) if(abs(cnt1[i] - cnt2[i]) & 1) { ans = 0; break; }
        if(ans) putchar('1');
        else putchar('0');
    }
    return 0;
}