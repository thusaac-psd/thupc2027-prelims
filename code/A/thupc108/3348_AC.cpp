#include<bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T;cin>>T;
    while(T--){
        string a,b;cin>>a>>b;
        bool c[26]={};
        for(auto x:a) c[x-'a']^=1;
        for(auto x:b) c[x-'a']^=1;
        bool f=1;
        for(auto x:c) if(x) f=0;
        cout<<f; 
    }
    cout<<'\n';
}