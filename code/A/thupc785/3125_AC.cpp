#include<bits/stdc++.h>

using namespace std;

int T;
string A,B,as;
int cnt[26];

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>T;
    as.reserve(T);
    while(T--){
        cin>>A>>B;
        for(int i=0;i<26;i++){
            cnt[i]=0;
        }
        for(char c:A){
            cnt[c-'a']^=1;
        }
        for(char c:B){
            cnt[c-'a']^=1;
        }
        bool ok=1;
        for(int i=0;i<26;i++){
            if(cnt[i]){
                ok=0;
                break;
            }
        }
        as.push_back(ok?'1':'0');
    }
    cout<<as<<'\n';
    return 0;
}