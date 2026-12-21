#include<bits/stdc++.h>
#define eb emplace_back
#define ls p<<1
#define rs p<<1|1
#define mid (l+r>>1)
using namespace std;
const int N=2e5+10;
typedef long long ll;
const ll mod=1e9+7,rt=5;
int n,m;
int a[N];
int L[N],R[N];
string s;
inline void solve(){
    cin>>n;
    if(n==1){
        cout<<0<<'\n';
        return;
    }
    cout<<(n+1)/2<<endl;
    int k=(n+1)/2;
    for(int i=1;i<=k;i++){
        cout<<i<<" "<<i+k-1<<endl;
        L[i]=i;
        R[i]=i+k-1;
    }
    cin>>s;
    s=" "+s;
    int ans;
    if(s[1]=='1'){
        ans=R[1];
        for(int j=2;j<=k;j++){
            if(s[j]=='0'){
                ans=L[j]-1;
                break;
            }
        }
    }
    else{
        ans=n;
        for(int j=2;j<=k;j++){
            if(s[j]=='1'){
                ans=R[j];
                break;
            }
        }
    }
    cout<<ans<<endl;
}
int main(){
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    // cout.tie(0);
    // cin>>T;
    int T=1;
    while(T--) solve();
}