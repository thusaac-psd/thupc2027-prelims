#include<bits/stdc++.h>
#define For(i,j,k) for(auto i=(j);i<=(k);i++)
#define dFor(i,j,k) for(auto i=(j);i>=(k);i--)
using namespace std;
int cnta[26],cntb[26];
void solve(){
    string a,b;
    cin>>a>>b;
    memset(cnta,0,sizeof(cnta));
    memset(cntb,0,sizeof(cntb));
    for(char ch:a){
        cnta[ch-'a']++;
    }
    for(char ch:b){
        cntb[ch-'a']++;
    }
    For(i,0,25){
        if(cnta[i]%2!=cntb[i]%2){
            cout<<0;
            return ;
        }
    }
    cout<<1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    cout<<'\n';
    return 0;
}