#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
int cnt1[30],cnt2[30];
inline void solve(){
    memset(cnt1,0,sizeof(cnt1));
    memset(cnt2,0,sizeof(cnt2));
    string s,t; cin>>s>>t;
    int n=s.size();
    for(int i=0;i<n;i++)cnt1[s[i]-'a']++;
    n=t.size();
    for(int i=0;i<n;i++)cnt2[t[i]-'a']++;
    for(int i=0;i<26;i++){
        if(cnt1[i]%2!=cnt2[i]%2){
            cout<<0;
            return ;
        }
    }
    cout<<1;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin>>T;
    while(T--)solve();
    return 0;
}
/*

*/