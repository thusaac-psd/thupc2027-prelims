#include<bits/stdc++.h>
using namespace std;
#define int long long
int aqx=1,byx=1;
const int N=5;
int c[26];
void solve(){
    string ans;
    int n;cin>>n;
    for(int i=1;i<=n;i++){
        string a,b;cin>>a>>b;
        memset(c,0,sizeof(c));
        for(char x:a)c[x-'a']^=1;
        for(char x:b)c[x-'a']^=1;
        bool f=1;
        for(int j=0;j<26;j++)if(c[j])f=0;
        ans+='0'+f;
    }
    cout<<ans<<'\n';
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    // freopen("data.in","r",stdin);
    // freopen("data.out","w",stdout);
    for(;byx<=aqx;byx++)solve();
    return 0;
}