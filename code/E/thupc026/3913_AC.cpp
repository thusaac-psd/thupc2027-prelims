#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
signed main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>n,m=(n+1)/2;
    string s;
    cout<<m<<endl;
    for(int i=1;i<=m;i++) cout<<i<<" "<<i+n/2-1<<endl;
    cin>>s;
    if(s[0]=='1'){
        int cnt=0;
        while(cnt<m&&s[cnt]=='1') ++cnt;
        cout<<cnt<<endl;
    }else{
        int cnt=0;
        while(cnt<m&&s[cnt]=='0') ++cnt;
        cnt+=n/2;
        cout<<cnt<<endl;
    }
    return 0;
}