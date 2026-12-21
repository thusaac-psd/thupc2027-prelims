#include<bits/stdc++.h>
using namespace std;

int t[26];

void solve(){
    string A,B;
    cin>>A>>B;
    memset(t,0,sizeof(t));
    for(char c:A){
        t[c-'a']++;
    }
    for(char c:B){
        t[c-'a']--;
    }
    for(int i=0;i<26;i++){
        if(t[i]%2){
            cout<<"0";
            return;
        }
    }
    cout<<"1";
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}