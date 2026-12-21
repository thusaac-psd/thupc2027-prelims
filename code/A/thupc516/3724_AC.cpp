#include <bits/stdc++.h>
using namespace std;
vector<int> ans;
void solve(){
    string a, b;
    cin >> a >> b;
    int cnt[26] = {0};
    for(char c : a){
        cnt[c-'a']++;
    }
    for(char c : b){
        cnt[c-'a']++;
    }
    bool ok = true;
    for(int i=0; i<26; i++){
        if(cnt[i]%2!=0){
            ok = false;
            break;
        }
    }
    ans.push_back(ok?1:0);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    for(auto x: ans){
        cout << x;
    }
    cout << '\n';
    return 0;
}