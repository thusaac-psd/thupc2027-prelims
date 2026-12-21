#include<bits/stdc++.h>
using namespace std;
int t, cn[26];
string a, b;
inline void solve(){
    cin>>a>>b;
    for(int i = 0;i < 26;i = -~i) cn[i] = 0;
    for(int i = 0;i < a.length();i = -~i) cn[a[i] - 'a'] ^= 1;
    for(int i = 0;i < b.length();i = -~i) cn[b[i] - 'a'] ^= 1;
    for(int i = 0;i < 26;i = -~i){
        if(cn[i]){
            cout<<0;
            return ;
        }
    }
    cout<<1;
    return ;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin>>t;
    while(t --) solve();
    return 0;
}