#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e6+6;
string s,t;
ll ans[40];
int solve(){
    cin>>s>>t;
    for(ll i=0;i<'z'-'a';i++) ans[i]=0;
    for(ll i=0;i<s.size();i++) ans[s[i]-'a']++;
    for(ll i=0;i<t.size();i++) ans[t[i]-'a']--;
    ll f=1;
    for(ll i=0;i<'z'-'a';i++){
        ans[i]=max(ans[i],-ans[i]);
        if(ans[i]%2){
            f=0;
            break;
        } 
    }
    if(f) printf("1");
    else printf("0");
    return 0;
}
ll T=1;
int main(){
    // freopen("a.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>T;
    while(T--) solve();
    return 0;
}