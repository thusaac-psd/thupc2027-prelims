#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--){
        string s,t;
        cin>>s>>t;
        vector<int> S(26),T(26);
        for(char c:s){
            S[c-'a']^=1;
        }
        for(char c:t){
            T[c-'a']^=1;
        }
        if(S==T){
            cout<<'1';
        }else{
            cout<<'0';
        }
    }
}