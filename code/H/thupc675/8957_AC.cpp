#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int a[2000005],deg[2000005],xr[2000005],qe[2000005];
ll dp[2000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;cin>>T;
    while(T--){
        int n;cin>>n;
        ll ans=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            ll av=llabs(a[i]);
            dp[i]=av;
            if(2*av>ans) ans=2*av;
            deg[i]=xr[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            deg[u]++;deg[v]++;
            xr[u]^=v;xr[v]^=u;
        }
        int l=0,r=0;
        for(int i=1;i<=n;i++)
            if(deg[i]==1) qe[r++]=i;
        for(int i=1;i<n;i++){
            int u=qe[l++];
            int p=xr[u];
            ll v=dp[u]+llabs((ll)a[u]-a[p]);
            if(dp[p]+v>ans) ans=dp[p]+v;
            if(v>dp[p]) dp[p]=v;
            xr[p]^=u;
            if(--deg[p]==1) qe[r++]=p;
        }
        cout<<(ans>>1)<<endl;
    }
    return 0;
}