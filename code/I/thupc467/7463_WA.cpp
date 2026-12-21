#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long


vector<ll> mian(int x[], int y[]) {
    vector<ll> e;
    for (int i = 1; i <= 3; i++) {
        for (int j = i + 1; j <= 3; j++) {
            ll dx = x[i] - x[j];
            ll dy = y[i] - y[j];
            e.push_back(dx * dx + dy * dy);
        }
    }
    sort(e.begin(), e.end());
    return e;
}
int x[10],y[10];
int tx[10],ty[10];

void solve() {
    for (int i=1;i<=3;i++) cin>>x[i]>>y[i];
    for (int i=1;i<=3;i++) cin>>tx[i]>>ty[i];
    if (mian(x,y)!=mian(tx,ty)) {
        cout<<"NO";
        return;
    }


    if (gcd(x[1],gcd(x[2],x[3]))!=gcd(tx[1],gcd(tx[2],tx[3]))) {
        cout<<"NO";
        return;
    }
    if (gcd(y[1],gcd(y[2],y[3]))!=gcd(ty[1],gcd(ty[2],ty[3]))) {
        cout<<"NO";
        return;
    }

    int res=0,res1=0;
    for (int i=1;i<=3;i++) {
        for (int j=i+1;j<=3;j++) {
            if (gcd(x[i],x[j])==gcd(tx[i],tx[j])) {
                res++;
            }
        }
    }


    for (int i=1;i<=3;i++) {
        for (int j=i+1;j<=3;j++) {
            if (gcd(y[i],y[j])==gcd(ty[i],ty[j])) {
                res1++;
            }
        }
    }

    if (res==res1&&res>=2) {
        cout<<"YES";
    }else cout<<"NO";

}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int T=1;
    cin>>T;
    while (T--) {
        solve();
        cout<<"\n";
    }
    return 0;
}