#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    int n;
    cin>>n;
    int m=n-2;
    int ans=n;
    if (n==2) {
        cout<<1<<endl;
        cout<<1<<' '<<2<<endl;
        string A;cin>>A;
        if (A[0]=='1')ans=1;
        else ans=2;
        cout<<ans<<endl;
        return ;
    }
    if (n==3) {
        cout<<2<<endl;
        cout<<1<<" "<<2<<endl<<2<<" "<<3<<endl;
        string A;cin>>A;
        if (A[0]==A[1]) {
            if (A[0]=='1')ans=2;
            else ans=3;
        }
        else {
            if (A[0]=='1')ans=1;
            else ans=3;
        }
        cout<<ans<<endl;
        return ;
    }
    cout<<m<<endl;
    for (int i=1;i<=n-2;i++) {
        cout<<i<<" "<<i+1<<endl;
    }
    string A;
    cin>>A;
    for (int i=0;i<(int)A.size();i++) {
        if (A[i]=='1') {
            if (i<(int)A.size()-1&&A[i+1]=='1')ans=i+1;
            else ans=i;
        }
    }
    cout<<ans<<endl;
}
int main() {
    int t=1;
    //cin>>t;
    while (t--) {
        solve();
    }
cout<<endl;
    return 0;

}