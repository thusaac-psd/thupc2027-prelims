#include <bits/stdc++.h>
using namespace std;
int t[30];
string s1,s2;
void solve(){
    for(int i=0;i<=25;i++){
        t[i]=0;
    }
    cin>>s1;
    cin>>s2;
    for(int i=0;i<s1.size();i++){
        t[s1[i]-'a']++;
    }
    for(int i=0;i<s2.size();i++){
        t[s2[i]-'a']--;
    }
    bool flag=true;
    for(int i=0;i<=25;i++){
        if((abs(t[i]))%2==1) flag=false;
    }
    if(flag) cout<<1;
    else cout<<0;
    return ;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}