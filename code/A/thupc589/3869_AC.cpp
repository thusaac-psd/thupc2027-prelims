#include<bits/stdc++.h>
using namespace std;
string s,t; int T;
int c0[26],c1[26];
int main() {
    ios::sync_with_stdio(0);
    cin>>T;
    while(T--) {
        cin>>s>>t;
        for(int i=0;i<26;i++) c0[i]=c1[i]=0;
        for(int i=0;i<s.size();i++) c0[s[i]-'a']^=1;
        for(int i=0;i<t.size();i++) c1[t[i]-'a']^=1;
        int c=0;
        for(int i=0;i<26;i++) c+=c0[i]!=c1[i];
        if(c) cout<<0;
        else cout<<1;
    }
}