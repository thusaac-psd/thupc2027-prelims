#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int main(){
    ll n;cin>>n;ll m=(n+1)/2;
    cout<<m<<endl;
    for(ll i=1;i<=m;i++) cout<<i<<' '<<i+m-1<<endl;
    string s;cin>>s;s='*'+s;
    if(s[1]=='0'&&s[m]=='0') cout<<n<<endl;
    else if(s[1]=='1'&&s[m]=='1') cout<<m<<endl;
    else if(s[1]=='1'&&s[m]=='0'){
        ll ans=0;
        for(ll i=1;i<=m;i++) if(s[i]=='1') ans++;
        cout<<ans<<endl;
    }
    else{
        ll ans=0;
        for(ll i=1;i<=m;i++) if(s[i]=='0') ans++;
        cout<<ans+m<<endl;
    }
}