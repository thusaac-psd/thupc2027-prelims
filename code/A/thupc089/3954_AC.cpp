#include<bits/stdc++.h>
using namespace std;
int T;
string a,b;
int st[30];
void solve(){
    memset(st,0,sizeof(st));
    cin>>a>>b;
    for(int i=0;i<a.size();++i)
        st[a[i]-'a']^=1;
    for(int i=0;i<b.size();++i)
        st[b[i]-'a']^=1;
    int ans=1;
    for(int i=0;i<26;++i)
        if(st[i])ans=0;
    cout<<ans;
}signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>T;T;--T)solve();
    return 0;
}