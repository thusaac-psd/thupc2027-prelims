#include <bits/stdc++.h>
using namespace std;
#define int long long
int t;
string a,b;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        cin>>a>>b;
        int s1=0,s2=0;
        for(auto c:a)s1^=1<<c-'a';
        for(auto c:b)s2^=1<<c-'a';
        cout<<(s1==s2);
    }
}