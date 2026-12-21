#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
int n,a[N],m,c[N];
inline void solve(){
    cin>>n;
    int k=(n+1)/2;
    cout<<k<<'\n';
    for(int i=1;i<=k;i++){
        cout<<i<<' '<<i+n-k-1<<'\n';
    }
    int len=n-k;
    cout.flush();
    string s; cin>>s; s=" "+s;
    if(s[1]=='1'){
        int j=1;
        while(s[j]=='1')j++;
        //j是第一个为0的
        cout<<j-1<<'\n';
        cout.flush();
        return ;
    }
    for(int i=1;i<=k;i++){
        if(s[i]=='1'){
            cout<<i+n-k-1<<'\n';
            cout.flush();
            return ;
        }
    }
    cout<<n<<'\n';
    cout.flush();
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int Tc=1;
    while(Tc--)solve();
    return 0;
}
/*

*/