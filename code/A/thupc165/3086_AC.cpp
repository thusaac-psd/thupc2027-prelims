#include<bits/stdc++.h>
using namespace std;
int cnt[2][30];
int T;
string s,t;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=0;i<26;i++) cnt[0][i]=cnt[1][i]=0;
        cin>>s>>t;
        for(int i=0;i<s.size();i++){
            cnt[0][s[i]-'a']++;
        }
        for(int i=0;i<t.size();i++){
            cnt[1][t[i]-'a']++;
        }
        bool ok=1;
        for(int i=0;i<26;i++){
            ok&=(cnt[0][i]%2==cnt[1][i]%2);
        }
        cout<<ok;
    }
}