#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
string s1,s2;
int t1[27],t2[27];
void solve(){
    memset(t1,0,sizeof(t1));
    memset(t2,0,sizeof(t2));
    cin>>s1>>s2;
    for(char c:s1) t1[c-'a']++;
    for(char c:s2) t2[c-'a']++;
    bool f=1;
    for(int i=0;i<=26;i++) f&=(abs(t1[i]-t2[i])%2==0);
    cout<<f;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}