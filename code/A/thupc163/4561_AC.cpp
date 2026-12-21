#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    string ans;
    ans.reserve(T);
    while(T--){
        string A,B;
        cin>>A>>B;
        int a[26]={};
        int b[26]={};
        for(char c:A){
            a[c-'a']^=1;
        }
        for(char c:B){
            b[c-'a']^=1;
        }
        bool ok=true;
        for(int i=0;i<26;i++){
            if(a[i]!=b[i]){
                ok=false;
                break;
            }
        }
        ans+=ok?'1':'0';
    }
    cout<<ans<<'\n';
    return 0;
}