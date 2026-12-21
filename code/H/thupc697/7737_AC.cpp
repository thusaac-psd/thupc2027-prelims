#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
#define F(x) x.first
#define S(x) x.second
#define endl '\n'
#define int long long
const int mn=4e6+10;
int n,a[mn],d[mn];
vector<pair<int,int>> to[mn];
int dep[mn];
void dfs(int now,int fa){
    for(auto [sub,len] : to[now]){
        if(sub==fa)continue;
        dep[sub]=dep[now]+len;
        dfs(sub,now);
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=n<<1;i++)
        d[i]=dep[i]=0,to[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        to[u].push_back({v,abs(a[u]-a[v])});
        to[v].push_back({u,abs(a[u]-a[v])});
        d[u]++;d[v]++;
    }
    if(n==1){
        cout<<abs(a[1])<<endl;
        return;
    }
    int tot=n;
    for(int i=1;i<=n;i++)
        if(d[i]==1){
            to[++tot].push_back({i,abs(a[i])});
            to[i].push_back({tot,abs(a[i])});
        }
    n=tot;
    dfs(1,0);
    int maxi=0,maxx=0;
    for(int i=1;i<=n;i++){
        if(maxx<dep[i])
            maxx=dep[i],maxi=i;
        dep[i]=0;
    }
    dfs(maxi,0);
    for(int i=1;i<=n;i++){
        if(maxx<dep[i])
            maxx=dep[i],maxi=i;
        dep[i]=0;
    }
    cout<<maxx/2<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}