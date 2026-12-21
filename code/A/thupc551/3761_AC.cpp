#include<bits/stdc++.h>
using namespace std;
string a,b;
int c[26];
void Solve(){
    memset(c,0,sizeof(c));
    cin>>a>>b;
    for(auto x:a){
        ++c[x-'a'];
    }
    for(auto x:b){
        ++c[x-'a'];
    }
    for(int i=0;i<26;++i){
        if(c[i]&1){
            cout<<0;
            return;
        }
    }
    cout<<1;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)Solve();
    return 0;
}