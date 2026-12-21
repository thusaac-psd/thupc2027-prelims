#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
signed main() {
    cin>>n;
    int m = (n+1)/2;
    cout<<m<<endl; cout.flush();
    for(int i=2;i<=m;i++) {
        cout<<i<<" "<<n-i+1<<endl;
    } cout.flush();
    cout<<1<<" "<<m;
    cout.flush();
    string s; cin>>s;
    for(int i=0;i<s.size();i++) {
        if(i == 0) {
            if(s[i] == '0') {
                if(s[s.size()-1] == '1') cout<<1;
                else cout<<n;
                return 0;
            } 
        } else {
            if(s[i] == '0' && s[i-1] == '1') {
                if(s[s.size()-1] == 1) cout<<i-1;
                else cout<<n-(i-1)+1;
                return 0;
            }
        }
    }
    return 0;
}