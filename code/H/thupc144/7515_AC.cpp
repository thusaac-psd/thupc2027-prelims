#include<bits/stdc++.h>
using namespace std;
const int NR=2e6+10;
#define int long long
int n,a[NR],f[NR],ans;
vector<int>g[NR];
#define pb emplace_back

void dfs(int id,int fath){
    vector<int>buc;buc.pb(abs(a[id]));
    for(int x:g[id])
        if(x!=fath)dfs(x,id),buc.pb(f[x]+abs(a[id]-a[x]));
    sort(buc.begin(),buc.end());reverse(buc.begin(),buc.end());
    if(buc.size()>1)ans=max(ans,buc[0]+buc[1]);
    f[id]=buc[0];
}

void solve(){
    cin>>n;ans=0;
    for(int i=1;i<=n;i++)cin>>a[i],ans=max(ans,abs(a[i])*2);
    for(int i=1,x,y;i<n;i++)
        cin>>x>>y,g[x].pb(y),g[y].pb(x);
    dfs(1,0);
    cout<<ans/2<<'\n';
    for(int i=1;i<=n;i++)g[i].clear(),f[i]=0;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while(T--)solve();
    return 0;
}