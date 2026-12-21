#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5+5;
int n,m;
struct areas{
    int l,r;
} a[N];
string s;
signed main() {
    //ios::sync_with_stdio(false);
    //cin.tie(0), cout.tie(0);
    cin>>n;
    a[++m]={1,n>>1};
    int l = n>>1,r=l+1;
    while(l>=1&&r<=n){
        a[++m]={l,r};
        --l,++r;
    }
    if(n%2==0)--m;
    cout<<m<<endl;
    for(int i = 1;i<=m;++i)cout<<a[i].l<<' '<<a[i].r<<endl;
    cin>>s;
    s=' '+s;
    int ll=1,rr=n;
    for(int i = 1;i<=m;++i){
        if(s[i]=='0')continue;
        ll=max(ll,a[i].l),rr=min(rr,a[i].r);
    }
    cout<<ll<<endl;
    return 0;
}