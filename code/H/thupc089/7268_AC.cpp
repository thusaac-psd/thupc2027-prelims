#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5;
int T,n,a[N];
int f[N],ans;
vector<int> e[N];
void dfs(int u,int fa){
    int s1=abs(a[u]),s2=-1;
    ans=max(ans,s1*2);
    for(int v:e[u])if(v!=fa){
        dfs(v,u);
        int t=f[v]+abs(a[u]-a[v]);
        if(t>=s1)s2=s1,s1=t;
        else if(t>s2)s2=t;
    }f[u]=s1;
    if(s2>=0)ans=max(ans,s1+s2);
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i)
        cin>>a[i];
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,
        e[u].push_back(v),
        e[v].push_back(u);
    ans=0;dfs(1,0);cout<<ans/2<<'\n';
    for(int i=1;i<=n;++i)
        // cout<<f[i]<<' '<<g[i]<<'\n',
        a[i]=f[i]=0,e[i].clear();
}signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>T;T;--T)solve();
    return 0;
}