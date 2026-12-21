#include<bits/stdc++.h>
using namespace std;
int cnt[26];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin>>T;
    string ans;
    while(T--){
        string a,b;
        cin>>a>>b;
        memset(cnt,0,sizeof(cnt));
        int n=a.size(),m=b.size();
        for(int i=0;i<n;++i) cnt[a[i]-'a']^=1;
        for(int i=0;i<m;++i) cnt[b[i]-'a']^=1;
        bool fl=1;
        for(int i=0;i<26;++i) if(cnt[i]) fl=0;
        if(fl) ans+='1';
        else ans+='0';
    }
    cout<<ans<<'\n';
    return 0;
}