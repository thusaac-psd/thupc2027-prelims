#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    ll  n;
    ll ans;
    cin>>n;
    ll m=n/2+n%2;
    cout<<m<<endl;
    cout<<1<<" "<<n/2<<endl;
    string s;
    if (n%2==0) {
        ll l=2,r=n-1;
        while (l<r) {
            cout<<l<<" "<<r<<endl;
            l++;
            r--;
        }
        cin>>s;

        if (s[0]=='1'){
            ans=1;
            for (int i=1;i<m;i++) {
                if (s[i]=='1')ans++;
                else {
                    cout<<ans<<endl;
                    return;
                }
            }
        }
        else {
            ans=n;
            for (int i=1;i<m;i++) {
                if (s[i]=='1')ans--;
                else {
                    cout<<ans<<endl;
                    return;
                }
            }
        }
    }
    else {
        ll l=1,r=n-1;
        while (l<r) {
            cout<<l<<" "<<r<<endl;
            l++;
            r--;
        }
        cin>>s;

        if (s[0]=='1'){
            ans=0;
            for (int i=1;i<m;i++) {
                if (s[i]=='1')ans++;
                else {
                    cout<<ans<<endl;
                    return;
                }
            }
        }
        else {
            ans=n;
            for (int i=1;i<m;i++) {
                if (s[i]=='1')ans--;
                else {
                    cout<<ans<<endl;
                    return;
                }
            }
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
