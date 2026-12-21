#include<bits/stdc++.h>
using namespace std;
#define sto ios::sync_with_stdio(0)
#define orz cin.tie(0);cout.tie(0)
#define endl "\n"
#define int long long
const int N=2e6+10;
int n,a[N],ans,sum[N];
vector<int> g[N];
void dfs(int x,int fa){
    int ma1=0,ma2=0;
    sum[x]=a[x];
    for(auto i:g[x]){
        if(i==fa) continue;
        dfs(i,x);
        if(sum[i]>=ma1)ma2=ma1,ma1=sum[i];
        else if(sum[i]>=ma2)ma2=sum[i];
    }
    sum[x]=max(a[x],ma2);
    ans+=sum[x]+max(0ll,ma2-a[x]);
    for(auto i:g[x]){
        if(i==fa) continue;
        ans-=min(sum[x],sum[i]);
    }
}
signed main(){
    sto;orz;
    int T;cin>>T;
    while(T--){
        cin>>n;ans=0;
        for(int i=1;i<=n;i++) cin>>a[i],sum[i]=0,g[i].clear();
        for(int i=1;i<n;i++){
            int x,y;cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs(1,0);cout<<ans<<endl;
    }
    return 0;
}