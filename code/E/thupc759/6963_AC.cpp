#include <bits/stdc++.h>
using namespace std;
#define IOS ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#define LL long long
const LL N=1e6+5,INF=1e9,mod=1e9+7;
int n;
void solve(){
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)
        cout<<i+1<<" "<<min(n,i+m)<<endl;
    string s;
    cin>>s;
    s=' '+s;
    bool s1=0;;
    for(int i=1;i<=m;i++){
        if(s[i]!='0')
            s1=1;
    }
    if(!s1){
        cout<<1<<endl;
        return;
    }
    for(int i=1;i<m;i++){
        if(s[i]=='1'&&s[i+1]=='0'){
            cout<<i+1<<endl;
                return;
        }
    }
    if(s[1]=='1'&&s[m]=='1'){
        cout<<m+1<<endl;
        return;
    }
    for(int i=m+2;i<=n;i++){
        if(s[i-m]=='1'&&s[i-m-1]=='0'){
            cout<<i<<endl;
            return;
        }
    }
}

void init(){

}

int main(){
    int t=1;
    //cin>>t;
    while(t--){
        init();
        solve();
    }
    return 0;
}