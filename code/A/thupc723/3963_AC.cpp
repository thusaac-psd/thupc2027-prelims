#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e6+5;
int T,i,ca[30],cb[30];
string A,B;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>T;
    string ans;
    ans.reserve(T);
    while(T--){
        cin>>A>>B;
        memset(ca,0,sizeof ca);
        memset(cb,0,sizeof cb);
        for(char c:A)ca[c-'a']^=1;
        for(char c:B)cb[c-'a']^=1;
        bool ok=true;
        for(i=0;i<26;i++){
            if(ca[i]!=cb[i]){
                ok=false;
                break;
            }
        }
        ans.push_back(ok?'1':'0');
    }
    cout<<ans<<'\n';
    return 0;
}