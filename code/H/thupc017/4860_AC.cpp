//when you use vector or deque,pay attention to the size of it.
//by OldDriverTree
#include<bits/stdc++.h>
//#include<atcoder/all>
//#include<bits/extc++.h>
#define range(vec) vec.begin(),vec.end()
#define tup array<int,3>
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
//using namespace atcoder;
//using namespace __gnu_pbds;
//using mint=modint998244353;
const int N=2e6+1,inf=-1e18;
int n,a[N],g[3][3],f[N][3][3];
vector<int> G[N];

int read() {
    int x=0; bool _=true; char c=0;
    while (!isdigit(c) ) _&=(c!='-'),c=getchar();
    while (isdigit(c) ) x=x*10+(c&15),c=getchar();
    return _?x:-x;
}
void dfs(int u,int fa)
{
    for (int l=0;l<3;l++)
        for (int r=l;r<3;r++) f[u][l][r]=inf;
    for (int i=0;i<3;i++) f[u][i][i]=(i-1)*a[u];
    for (int v:G[u]) if (v^fa) {
        dfs(v,u);
        for (int l=0;l<3;l++)
            for (int r=l;r<3;r++)
                g[l][r]=inf;
        for (int x=-1;x<2;x++)
            for (int y=x;y<2;y++) if (f[u][x+1][y+1]>inf)
                for (int l=-1;l<2;l++)
                    for (int r=l;r<2;r++) if (f[v][l+1][r+1]>inf) {
                        int s=min(x,x+l),t=max(y,y+r);
                        if (s<-1||t>1) continue;
                        g[s+1][t+1]=max(g[s+1][t+1],f[u][x+1][y+1]+f[v][l+1][r+1]);
                    }
        for (int l=0;l<3;l++)
            for (int r=l;r<3;r++)
                f[u][l][r]=g[l][r];
    }
}
main()
{
    int T=read();
    while (T--) {
        n=read();
        for (int i=1;i<=n;i++) a[i]=read(),G[i].clear();
        for (int i=1;i<n;i++) {
            int x=read(),y=read();
            G[x].push_back(y),G[y].push_back(x);
        }
        dfs(1,0); int ans=inf;
        for (int l=0;l<3;l++)
            for (int r=l;r<3;r++)
                ans=max(ans,f[1][l][r]);
        printf("%lld\n",ans);
    }
    return 0;
}