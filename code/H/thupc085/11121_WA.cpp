#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        vector<int> a(n+1);
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        vector<int> d(n+1,0);
        vector<pair<int,int> > e(n-1);
        for(int i=0;i<n-1;i++){
            int u,v;
            cin>>u>>v;
            e[i]={u,v};
            ++d[u];
            ++d[v];
        }
        int sum=0;
        for(int i=1;i<=n;i++){
            sum+=llabs(a[i]);
        }
        for(auto [u,v]:e){
            if(a[u]>0&&a[v]>0){
                sum-=min(a[u],a[v]);
            }else if(a[u]<0&&a[v]<0){
                sum-=min(-a[u],-a[v]);
            }
        }
        for(int i=1;i<=n;i++){
            if(a[i]==0){
                sum-=max((int)0,d[i]-2);
            }
        }
        if(sum<0) sum=0;
        cout<<sum<<endl;
    }
}