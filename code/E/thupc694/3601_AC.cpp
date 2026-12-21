#include<bits/stdc++.h>
using namespace std;
#define sto ios::sync_with_stdio(0)
#define orz cin.tie(0);cout.tie(0)
// #define endl "\n"
#define int long long
signed main(){
    sto;orz;
    int n;cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++) cout<<i<<' '<<i+m-1<<endl;
    char b,c;cin>>b;
    int cnt=(b=='1');
    for(int i=2;i<=m;i++){
        cin>>c;cnt+=(c=='1');
    }
    int p=0;
    if(b=='1') p=cnt;
    else p=2*m-cnt;
    cout<<p<<endl;
    return 0;
}