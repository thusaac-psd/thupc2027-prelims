#include<bits/stdc++.h>
// #define int long long
using namespace std;
int n;
signed main() {
    cin>>n;
    int m = (n+1)/2;
    cout<<m<<endl;
    for(int i=2;i<=m;i++) cout<<i<<" "<<n-i+1<<endl;
    cout<<1<<" "<<m<<endl;
    string s; cin>>s;
    int cnt = 0;
    for(int i = 0; i < m; i++) {
        if(s[i] == '1') cnt++;
        else break;
    }
    if(s[(int)s.size()-1]=='1') cout<<cnt+1<<endl;
    else cout<<n-cnt<<endl;
    return 0;
}