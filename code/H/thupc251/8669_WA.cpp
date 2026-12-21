#include <bits/stdc++.h>
#define in(x) freopen(#x".in","r",stdin)
#define out(x) freopen(#x".out","w",stdout)
#define ll long long
#define int long long
#define vector basic_string
#define pii array<int,2>
using namespace std;
ll read(){
    ll s=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9') (ch=='-')&&(f=-1),ch=getchar();
    while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
    return s*f;
}
int t,n,f[2000010][3][3],a[2000010];
vector<int>e[2000010];
int g[3][3];
void dfs(int u,int fa){
    memset(f[u],-0x3f,sizeof f[u]);
    f[u][1][1]=0,f[u][2][2]=a[u],f[u][0][0]=-a[u];
    for(int v:e[u]){
        if(v==fa) continue;
        dfs(v,u);
        memset(g,-0x3f,sizeof g);
        for(int x:{0,1,2})
            for(int y:{0,1,2})
                for(int px:{0,1,2})
                    for(int py:{0,1,2}){
                        if(px==2&&x==2) continue;
                        if(py==0&&y==0) continue;
                        g[x+max(px-1,0ll)][y+max(py-1,0ll)]=
                        max(g[x+max(px-1,0ll)][y+max(py-1,0ll)],f[u][x][y]+f[v][px][py]);
                    }
        for(int x:{0,1,2}) for(int y:{0,1,2}) f[u][x][y]=g[x][y];
    }
    
}
signed main(){
    //ios::sync_with_stdio(false);
    t=read();
    while(t--){
        n=read();
        for(int i=1;i<=n;i++) a[i]=read(),e[i].clear();
        for(int i=1,u,v;i<n;i++){
            u=read(),v=read();
            e[u]+=v,e[v]+=u;
        }
        dfs(1,0);
        int ans=-1e18;
        for(int x:{0,1,2})
            for(int y:{0,1,2})
                ans=max(ans,f[1][x][y]);
        printf("%lld\n",ans);
    }
    return 0;
}