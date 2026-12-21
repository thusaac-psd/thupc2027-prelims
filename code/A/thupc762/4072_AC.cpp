#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    int t;
    cin>>t;
    while(t--){
        int have[26]={0};
        string a,b;
        cin>>a>>b;
        for(int i=0;i<a.length();i++) have[a[i]-'a']^=1;
        for(int i=0;i<b.length();i++) have[b[i]-'a']^=1;
        int yes=0;
        for(int i=0;i<26;i++) if(have[i]){
            cout<<'0';
            yes=1;
            break;
        }
        if(!yes)cout<<1;
    }
    cout<<endl;
}