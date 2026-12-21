#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5+5;
int n,m,cnt[N];
struct areas{
    int l,r;
} a[N];
bool vis[N];
string s;
signed main() {
    //ios::sync_with_stdio(false);
    //cin.tie(0), cout.tie(0);
    cin>>n;
    a[++m]={1,n>>1};
    int l = n>>1,r=l+1;
    if(n&1){
        a[1].r++,l++,r++;
    }
    while(l>=1&&r<=n){
        a[++m]={l,r};
        --l,++r;
    }
    if(n%2==0)--m;
    cout<<m<<endl;
    for(int i = 1;i<=m;++i)cout<<a[i].l<<' '<<a[i].r<<endl;
    cin>>s;
    s=' '+s;
    for(int i = 1;i<=m;++i){
        if(s[i]=='0'){
            cnt[a[i].l]++,cnt[a[i].r+1]--;
        }else{
            cnt[1]++,cnt[a[i].l]--,cnt[a[i].r+1]++,cnt[n+1]--;
        }
    }
    int num = 0,ans;
    for(int i = 1;i<=n;++i){
        num+=cnt[i];
        if(num>0)vis[i]=1;
        else ans=i;
    }
    cout<<ans;
    return 0;
}