#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int T;
    string ans="";
    cin>>T;
    while(T--){
        string s,t;
        cin>>s>>t;
        int m0=0,m1=0;
        for(int i=0;i<s.size();i++) m0^=1<<(s[i]-'a');
        for(int i=0;i<t.size();i++) m1^=1<<(t[i]-'a');
        ans+=(m0==m1?"1":"0");
    }
    cout<<ans<<'\n';
    return 0;
}