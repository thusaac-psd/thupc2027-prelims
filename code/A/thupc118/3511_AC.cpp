#include <bits/stdc++.h>
using namespace std;

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while(T --){
        string s1,s2;
        cin >> s1 >> s2;
        vector<int> cnt1(26,0);
        vector<int> cnt2(26,0);
        for(int i = 0;i < s1.size();i ++){
            cnt1[s1[i] - 'a'] ++;
        }
        for(int i = 0;i < s2.size();i ++){
            cnt2[s2[i] - 'a'] ++;
        }
        bool flag = true;
        for(int i = 0;i < 26;i ++){
            if(cnt1[i] % 2 != cnt2[i] % 2){
                flag = false;
                break;
            }
        }
        cout << (flag ? 1 : 0);
    }
    cout << "\n";
}