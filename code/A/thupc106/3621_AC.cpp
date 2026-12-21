#include<bits/stdc++.h>
#define int long long
using namespace std;
int cnt1[1001],cnt2[1001];
void solve(){
    string s1,s2;
    cin>>s1>>s2;
    for(int i='a';i<='z';++i)cnt1[i]=cnt2[i]=0;
    for(int i=0;i<s1.length();++i)cnt1[s1[i]]++;
    for(int i=0;i<s2.length();++i)cnt2[s2[i]]++;
    for(int i='a';i<='z';++i){
        cnt1[i]%=2,cnt2[i]%=2;
        if(cnt1[i]!=cnt2[i]){
            cout<<"0";
            return;
        }
    }
    cout<<"1";
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--)solve();
}