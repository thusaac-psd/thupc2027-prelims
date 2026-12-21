#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define N 200005
#define inf 1000000000
#define mod 998244353
#define eps 1e-9
using namespace std;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int n;
    cin>>n;
    cout<<n/2+1<<"\n";
    if(n%2==1) {
        for(int i=1;i<=n/2+1;i++) {
            cout<<i<<" "<<(i+n/2)<<endl;
        }
        string s;
        cin>>s;
        int ans=0;
        for(auto p:s) {
            if(p=='0') ans+=2;
            else break;
        }
        for(auto p:s) {
            if(p=='1')  ans++;
        }
        cout<<ans<<endl;
    } else {
        for(int i=1;i<=n/2;i++) {
            cout<<i<<" "<<(i+n/2)<<endl;
        }
        cout<<n/2<<" "<<n/2<<endl;
        string s;
        cin>>s;
        int ans=0,suc=0;
        for(int i=0;i<n/2;i++) {
            if(s[i]=='1') ans++;
        }
        if(ans!=n/2) {
            for(int i=0;i<n/2;i++) {
                if(s[i]=='0') ans+=2,suc=1;
                else break;
            }
            cout<<ans+suc<<endl;
        } else {
            if(s[n/2]=='1')  cout<<n/2<<endl;
            else cout<<n/2+1<<endl;
        }
    }
    return 0;
}