#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e5+50,INF=1e18;
string a,b;
int cnta[30],cntb[30],T;
void solve(){
    cin>>a>>b;
    memset(cnta,0,sizeof(cnta));
    memset(cntb,0,sizeof(cntb));
    for(int i=0;i<(int)a.size();i++) cnta[a[i]-'a']^=1;
    for(int i=0;i<(int)b.size();i++) cntb[b[i]-'a']^=1;
    for(int i=0;i<=26;i++) if(cnta[i]!=cntb[i]){cout<<0;return;}
    cout<<1;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--) solve();
    return 0;
}
//g++ 20261213.cpp -o 20261213 -O2 -Wall
//./20261213