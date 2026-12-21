#include<bits/stdc++.h>
using namespace std;
string s1,s2;
int cnt[26];
bool flg;
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int T;cin>>T;while(T--){
        cin>>s1>>s2;
        flg=1;
        memset(cnt,0,sizeof cnt);
        for(char ch:s1)cnt[ch-'a']++;
        for(char ch:s2)cnt[ch-'a']--;
        for(int i=0;i<26;i++){
            if(cnt[i]&1){
                flg=0;
                break;
            }
        }
        if(flg)cout<<'1';
        else cout<<'0';
    }
    return 0;
}