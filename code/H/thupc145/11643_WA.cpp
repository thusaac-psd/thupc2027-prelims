#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int>a(n+1);
        int ans=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            ans+=abs(a[i]);
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            if((a[u]>0&&a[v]>0)||(a[u]<0&&a[v]<0)){
                ans-=min(llabs(a[u]),abs(a[v]));
            }
        }
        cout<<ans<<"\n";
    }
    return 0;
}