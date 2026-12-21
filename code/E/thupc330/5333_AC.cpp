#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5 + 10;
void solve() {
    int n; cin>> n;
    int m = (n + 1) / 2;
    cout<< m<< endl;
    for(int i = 1; i <= m; i++) {
        cout<< i << " "<< i + m - 1<< endl;    
    }
    string s; cin>> s;
    int l = 1, r = (n + 1) / 2; r *= 2;
    bool all0 = 1;
    if(s[0] == '1') all0 = 0;
    for(int i=1;i<m;i++){
        if(s[i]=='1') all0=0;
        if(s[i-1]!=s[i]){
            if(s[i]=='1'){
                cout<<i+m<<endl;
                return ;
            }else {
                cout<<i<<endl;
                return;
            }
        }
    }
    //cerr<< "out\n";
    if(all0) cout<< n<< endl;
    else cout<< (n+1)/2<< endl;
}
signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int T = 1; 
    //cin>> T; 
    while(T--) solve();
    return 0;
}