#include <bits/stdc++.h>
using namespace std;
#define IOS ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#define LL long long
#define endl '\n'
const LL N=1e6+5,INF=1e9,mod=1e9+7;

void solve(){
    string a,b;
    cin>>a>>b;
    int la[27],lb[27];
    memset(la,0,sizeof(la));
    memset(lb,0,sizeof(lb));
    for(int i=0;i<a.size();i++)
        la[a[i]-'a']++;
    for(int i=0;i<b.size();i++)
        lb[b[i]-'a']++;
    for(int i=0;i<26;i++){
        if(la[i]%2!=lb[i]%2){
            cout<<0;
            return;
        }
    }
    cout<<1;
}

void init(){

}

int main(){
    int t=1;
    cin>>t;
    while(t--){
        init();
        solve();
    }
    return 0;
}