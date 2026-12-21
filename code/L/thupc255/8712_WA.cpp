#include<bits/stdc++.h>
using namespace std;
const int N=2005,mod=1000000007,iv2=(mod+1)/2;
int n,k,a[N],b[N],dis[N][N],pw[N],lsh[N],keg[N];
vector<int>G[N];
void dfs(int rt,int p,int lst) {
    for (auto x:G[p]) {
        if (x!=lst) dis[rt][x]=dis[rt][p]+1,dfs(rt,x,p);
    }
}
void dfs1(int p,int lst,int d) {
    if (d*2==-k) keg[b[p]]++;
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
void dfs3(int rt,int p,int lst) {
    if (lst&&a[p]-dis[rt][p]==a[rt]) {
        ans2=(ans2+pw[now]-1)%mod;
        now++;
    }
    for (auto x:G[p]) {
        if (x!=lst) dfs3(rt,x,p);
    }
    if (lst&&a[p]-dis[rt][p]==a[rt]) now--;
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
    int m=unique(lsh+1,lsh+n+1)-lsh-1;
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
            memset(keg,0,sizeof keg);
            dfs1(i,0,0);
            for (int j=1;j<=n;j++) {
                if (keg[j]>=3) {
                    ans=(ans+pw[keg[j]])%mod;
                    ans=(ans-1-1ll*keg[j]*(keg[j]+1)/2%mod+mod)%mod;
                }
            }
        }
    }
    if (k==0) {
        for (int i=1;i<=n;i++) {
            dfs2(i,i,0);
            dfs3(i,i,0);
        }
        ans=(ans+1ll*ans2*iv2)%mod;
    }
    printf("%d\n",ans);
}
int main() {
    int T;
    scanf("%d",&T);
    while (T--) solve();
    return 0;
}