#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
#define F(x) x.first
#define S(x) x.second
#define endl '\n'
#define int long long
const int mn=2e6+10;
int n,a[mn],l[mn],r[mn],f[mn];
vector<int> to[mn];
void dfs(int now,int fa){
    if(fa && to[now].size()==1){
        if(a[now]>0)l[now]=a[now];
        else r[now]=-a[now];
        f[now]=abs(a[now]);
        return;
    }
    int sum=0;
    vector<int> L,R;
    for(int sub : to[now]){
        if(sub==fa)continue;
        dfs(sub,now);
        sum+=f[sub];
        L.push_back(l[sub]);
        R.push_back(r[sub]);
    }
    int x=a[now];
    sort(L.begin(),L.end());
    sort(R.begin(),R.end());
    if(L.size()>=2)
        l[now]=max(x,L[L.size()-2]);
    else l[now]=x;
    r[now]=l[now]-x;
    if(R.size()>=2)
        r[now]=max(r[now],max(-x,R[R.size()-2]));
    else r[now]=max(r[now],-x);
    l[now]=r[now]+x;
    for(int li : L)
        sum-=min(li,l[now]);
    for(int ri : R)
        sum-=min(ri,r[now]);
    f[now]=sum+l[now]+r[now];
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)
        l[i]=r[i]=f[i]=0,to[i].clear();
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    if(n==1){
        cout<<abs(a[1])<<endl;
        return;
    }
    dfs(1,0);
    cout<<f[1]<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}