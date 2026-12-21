#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=33;
int T,cnt1[N],cnt2[N];
string s,t;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        cin>>s>>t;bool ok=1;
        for(int i=0;i<26;i++)cnt1[i]=cnt2[i]=0;
        for(char c:s)cnt1[c-'a']++;
        for(char c:t)cnt2[c-'a']++;
        for(int i=0;i<26;i++)
            if(cnt1[i]%2!=cnt2[i]%2)ok=0;
        cout<<ok;
    }
    return 0;
}