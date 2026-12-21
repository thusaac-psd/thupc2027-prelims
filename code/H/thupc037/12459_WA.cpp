#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
const int N=2e6+5;
int T,n,a[N],b[N],c[N],d[N],e[N],f[N],ans[N];
vector<int> g[N];
void dfs0(int u,int fa){
    b[u]=a[u]-a[fa];
    for(int i=0;i<(int)g[u].size();i++){
        int v=g[u][i];
        if(v==fa) continue;
        dfs0(v,u);
    }
}
void dfs(int u,int fa){
    int mx1=0,mx2=0,mx3=0,mx4=0;
    for(int i=0;i<(int)g[u].size();i++){
        int v=g[u][i];
        if(v==fa) continue;
        dfs(v,u);
        if(c[v]>=mx1) mx3=mx1,mx1=c[v];
        else mx3=max(mx3,c[v]);
        if(d[v]<=mx2) mx4=mx2,mx2=d[v];
        else mx4=min(mx4,d[v]);
        ans[u]+=ans[v];
    }
    if(u==1){
        c[u]=mx1,d[u]=mx2,e[u]=mx3,f[u]=mx4;
        return;
    }
    if(b[u]>0)
        if(b[u]>=-mx2) c[u]=mx1+b[u]+mx2,d[u]=0,ans[u]+=-mx2;
        else c[u]=mx1,d[u]=b[u]+mx2,ans[u]+=b[u];
    else
        if(-b[u]>=mx1) c[u]=0,d[u]=mx1+b[u]+mx2,ans[u]+=mx1;
        else c[u]=b[u]+mx1,d[u]=mx2,ans[u]+=-b[u];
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
        int res=ans[1]+e[1]-f[1];
        b[1]+=f[1]+e[1],
        c[1]-=e[1],d[1]-=f[1];
        if(!c[1])
            if(b[1]>0) res+=max(b[1],-d[1]);
            else res+=-b[1]-d[1];
        else if(!d[1])
            if(b[1]>0) res+=b[1]+c[1];
            else res+=max(-b[1],c[1]);
        else{
            int res1=res,res2=res;
            res1+=c[1],b[1]+=c[1];
            if(b[1]>0) res1+=max(b[1],-d[1]);
            else res1+=-b[1]-b[1];
            res2+=-d[1],b[1]+=d[1]-c[1];
            if(b[1]>0) res2+=b[1]+c[1];
            else res2+=max(-b[1],c[1]);
            res=min(res1,res2);
        }
        printf("%lld\n",res);
        for(int i=1;i<=n;i++) a[i]=b[i]=c[i]=d[i]=e[i]=f[i]=ans[i]=0,g[i].clear();
    }
    return 0;
}