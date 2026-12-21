#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
const int N=2e6+5;
int T,n,a[N],b[N],c[N],d[N],ans[N],res1=0,res2=0;
vector<int> g[N];
void dfs0(int u,int f){
    b[u]=a[u]-a[f];
    for(int i=0;i<(int)g[u].size();i++){
        int v=g[u][i];
        if(v==f) continue;
        dfs0(v,u);
    }
}
void dfs(int u,int f){
    int mx1=0,mx2=0;
    for(int i=0;i<(int)g[u].size();i++){
        int v=g[u][i];
        if(v==f) continue;
        dfs(v,u);
        mx1=max(mx1,c[v]),mx2=min(mx2,d[v]),ans[u]+=ans[v];
        if(u==1&&c[v]) res1++;
        if(u==1&&d[v]) res2++;
    }
    if(u==1){
        c[u]=mx1,d[u]=mx2;
        return;
    }
    if(b[u]>0)
        if(b[u]>=-mx2) c[u]=mx1+b[u]+mx2,d[u]=0,ans[u]+=-mx2;
        else c[u]=mx1,d[u]=b[u]+mx2,ans[u]+=b[u];
    else
        if(-b[u]>=mx1) c[u]=0,d[u]=mx1+b[u]+mx2,ans[u]+=mx1;
        else c[u]=b[u]+mx1,d[u]=mx2,ans[u]+=-b[u];
    //printf("%lld %lld %lld %lld\n",u,ans[u],c[u],d[u]);
}
signed main(){
    scanf("%lld",&T);
    while(T--){
        scanf("%lld",&n);
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
        for(int i=1,x,y;i<n;i++){
            scanf("%lld%lld",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs0(1,0),dfs(1,0);
        int res=ans[1];
        if(res1==1){
            res+=-d[1],b[1]+=d[1];
            if(b[1]<0) res+=max(c[1],-b[1]);
            else res+=c[1]+b[1];
        }
        else if(res2==1){
            res+=c[1],b[1]+=c[1];
            if(b[1]>0) res+=max(b[1],-d[1]);
            else res+=-b[1]-d[1];
        }
        else
            res+=c[1],b[1]+=c[1],
            res+=-d[1],b[1]+=d[1],
            res+=abs(b[1]);
        printf("%lld\n",res);
        for(int i=1;i<=n;i++) a[i]=b[i]=c[i]=d[i]=ans[i]=0,g[i].clear();res1=res2=0;
    }
    return 0;
}