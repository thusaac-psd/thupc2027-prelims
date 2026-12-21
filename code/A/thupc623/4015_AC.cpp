#include <bits/stdc++.h>
using namespace std;
void solve(){
    string a,b;
    cin>>a>>b;
    if((a.size()&1)!=(b.size()&1)){
        cout<<0;
        return;
    }
    int S=0,T=0;
    for(char c:a) S^=(1<<c-'a');
    for(char c:b) T^=(1<<c-'a');
    if(S==T) cout<<1;
    else cout<<0;
}
int main(){
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}