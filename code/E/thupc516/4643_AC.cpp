#include <bits/stdc++.h>
using namespace std;
vector<int> ans;
void solve(){
    int n;
    cin >> n;
    int m = (n+1)/2;
    cout << m << '\n';
    for(int i=1; i<=m; i++){
        cout << i << ' ' << m+i-1 << '\n';
        // last:2*m-1
    }
    cout.flush();
    string s;
    cin >> s;
    int cnt = 0;
    for(char c: s){
        if(c=='1') cnt++;
    }
    int ans;
    if(s[0]=='1'){
        ans = cnt;
    }
    else{
        ans = 2*m-cnt;
    }
    cout << ans << '\n';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t = 1;
    // cin >> t;
    while(t--){
        solve();
    }
    return 0;
}