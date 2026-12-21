#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,n,a[2000010],b[2000010],d[2000010],ans;
vector<int> e[2000010];
void dfs(int fa,int x){
    b[x]=a[x];
    for(int v:e[x]){
        if(v==fa) continue;
        dfs(x,v);
        b[x]=max(b[x],a[v]);
    }
    ans+=abs(b[x])+(b[x]-a[x]);
    if(a[x]<0) d[x]=max(0LL,b[x]);
    else d[x]=b[x]-a[x];
    for(int v:e[x]){
        if(v==fa) continue;
        int XA=max(0LL,a[x])+d[x],XB=max(0LL,-a[x])+d[x];
        int YA=max(0LL,a[v])+d[v],YB=max(0LL,-a[v])+d[v];
        ans-=min(XA,YA),ans-=min(XB,YB);
    }
}
signed main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>T;
    while(T--){
        cin>>n,ans=0;
        for(int i=1;i<=n;i++) e[i].clear();
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        int mx=-2e9,rt=0;
        for(int i=1;i<=n;i++)if(a[i]>mx) mx=a[i],rt=i;
        dfs(0,rt);
        cout<<ans<<'\n';
    }
    return 0;
}