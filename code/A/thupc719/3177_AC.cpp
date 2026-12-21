#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

bool solve(){
    string s,t;
    int cnt[255] = {0};
    cin >> s >> t;
    for(int i = 0;i < s.length();i ++) cnt[s[i]] ++;
    for(int i = 0;i < t.length();i ++) cnt[t[i]] ++;
    for(int i = 'a';i <= 'z';i ++) if(cnt[i] & 1) return 0;
    return 1;
}

int main(){
    ios::sync_with_stdio(false);
    int T;
    cin >> T;
    while(T --){
        cout << (solve() ? 1 : 0);
    }
    cout << '\n';
    return 0;
}