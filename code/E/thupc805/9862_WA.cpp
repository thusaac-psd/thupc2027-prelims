#include<bits/stdc++.h>
using namespace std;


using ll=long long;

void solve() {
    ll  n;
    cin>>n;
    ll m=n/3*2;
    if (n%3==2)m++;
    cout<<m<<endl;
    for (int i=1;i<=n-2;i+=3) {
        cout<<i<<" "<<i+1<<endl;
        cout<<i+1<<" "<<i+2<<endl;

    }
    if (n%3==2) {
        cout<<n-1<<" "<<n-1<<endl;
    }
    string s;
    cin>>s;
    for (int i=0;i<m;i++) {
        if (s[i]=='1') {
            if (s[i+1]=='1') {
                cout<<(i+2)/2*3-1<<endl;
            }
            else {
                ll x=(i+2)/2*3-1;
                if (i%2==0)x--;
                else x++;
                cout<<x<<endl;
            }
            return;
        }
    }
    cout<<n<<endl;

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
