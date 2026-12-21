#include<bits/stdc++.h>
using namespace std;
namespace mycode{
    string s,t;
    int cs[30],ct[30];
    void solve(){
        for(int i=0;i<26;i++) cs[i]=ct[i]=0;
        cin>>s>>t;
        for(int i=0;i<s.size();i++) cs[s[i]-'a']^=1;
        for(int i=0;i<t.size();i++) ct[t[i]-'a']^=1;
        for(int i=0;i<26;i++) if(cs[i]!=ct[i]){printf("0");return;}
        printf("1");
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;cin>>t;
    while(t--) mycode::solve();
    return 0;
}
