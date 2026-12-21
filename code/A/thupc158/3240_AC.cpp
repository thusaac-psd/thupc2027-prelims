#include<bits/stdc++.h>
#define fo(i, l, r) for(int i = (l); i <= (r); ++i)
using namespace std;
int T, cnt1[26], cnt2[26];
string s1, s2;
signed main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> T; while(T--){
        cin >> s1 >> s2;
        for(auto ch : s1) cnt1[ch - 'a']++;
        for(auto ch : s2) cnt2[ch - 'a']++;
        bool flag = true;
        fo(i, 0, 25){
            if(cnt1[i] % 2 != cnt2[i] % 2){
                flag = false;
                break;
            }
        }
        cout << flag;
        for(auto ch : s1) cnt1[ch - 'a']--;
        for(auto ch : s2) cnt2[ch - 'a']--;
    }
    return 0;
}