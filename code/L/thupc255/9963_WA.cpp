#include<bits/stdc++.h>
using namespace std;
const int N=2005,mod=1000000007;
int n,k,m,a[N],b[N],dis[N][N],pw[N],lsh[N],keg[N],keg2[N],f[N][4][2];
vector<int>G[N];
void dfs(int rt,int p,int lst) {
    for (auto x:G[p]) {
        if (x!=lst) dis[rt][x]=dis[rt][p]+1,dfs(rt,x,p);
    }
}
void dfs1(int p,int lst,int d) {
    if (d*2==-k) keg[b[p]]++;
    if (d*2>-k&&(d*2+k)%2==0) {
        int t=(d*2+k)/2;
        int x=lower_bound(lsh+1,lsh+m+1,a[p]-t)-lsh;
        if (x<=m&&lsh[x]==a[p]-t) keg2[x]++;
        int y=lower_bound(lsh+1,lsh+m+1,a[p]+t)-lsh;
        if (y<=m&&lsh[y]==a[p]+t) keg2[y]++;
    }
    for (auto x:G[p]) {
        if (x!=lst) dfs1(x,p,d+1);
    }
}
int now,ans2;
void dfs2(int rt,int p,int lst) {
    if (lst&&a[p]+dis[rt][p]==a[rt]) {
        ans2=(ans2+pw[now]-1)%mod;
        now++;
    }
    for (auto x:G[p]) {
        if (x!=lst) dfs2(rt,x,p);
    }
    if (lst&&a[p]+dis[rt][p]==a[rt]) now--;
}
inline void solve() {
    scanf("%d %d",&n,&k);
    pw[0]=1;
    for (int i=1;i<=n;i++) G[i].clear(),pw[i]=pw[i-1]*2%mod;
    for (int i=1;i<n;i++) {
        int x,y;
        scanf("%d %d",&x,&y);
        G[x].push_back(y);
        G[y].push_back(x);
    }
    for (int i=1;i<=n;i++) dis[i][i]=0,dfs(i,i,0);
    for (int i=1;i<=n;i++) scanf("%d",&a[i]),lsh[i]=a[i];
    sort(lsh+1,lsh+n+1);
    m=unique(lsh+1,lsh+n+1)-lsh-1;
    for (int i=1;i<=n;i++) b[i]=lower_bound(lsh+1,lsh+m+1,a[i])-lsh;
    int ans=n;
    ans2=0;
    for (int i=1;i<=n;i++) {
        for (int j=i+1;j<=n;j++) {
            if (dis[i][j]+k==abs(a[i]-a[j])) ans++;
        }
    }
    if (k<0) {
        for (int i=1;i<=n;i++) {
            memset(f,0,sizeof f);
            for (int j=1;j<=m;j++) f[j][0][0]=1;
            for (auto x:G[i]) {
                memset(keg,0,sizeof keg);
                memset(keg2,0,sizeof keg2);
                dfs1(x,i,1);
                for (int j=1;j<=m;j++) {
                    int g[4][2];
                    for (int p=0;p<=3;p++) g[p][0]=f[j][p][0],g[p][1]=f[j][p][1];
                    for (int t=0;t<=3;t++) {
                        for (int u=0;u<=1;u++) {
                            f[j][min(t+1,3)][u]=(f[j][min(t+1,3)][u]+1ll*g[t][u]*keg[j])%mod;
                        }
                        f[j][t][1]=(f[j][t][1]+1ll*g[t][0]*keg2[j])%mod;
                    }
                }
            }
            for (int j=1;j<=m;j++) {
                for (int t=2;t<=3;t++) {
                    for (int u=0;u<=1;u++) {
                        if (t+u>=3) ans=(ans+f[j][t][u])%mod;
                    }
                }
            }
        }
    }
    if (k==0) {
        for (int i=1;i<=n;i++) dfs2(i,i,0);
        ans=(ans+ans2)%mod;
    }
    printf("%d\n",ans);
}
int main() {
    int T;
    scanf("%d",&T);
    while (T--) solve();
    return 0;
}

/*

1
5 -2
1 2
2 3
3 4
3 5
1 1919810 114514 0 0

*/