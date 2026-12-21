#include <bits/stdc++.h>
using namespace std;
const int N=2e3+10;
const int Mod=1e9+7;
typedef long long ll;

int T;
int n,k;
vector<int> g[N];
int dis[N][N];
int a[N];
int p2[N];
int ans;

void dfs(int u,int fa,int d,int *dis) {
    dis[u]=d;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u,d+1,dis);
    }
}

int f[N],dep[N];
int fk[N],fk1[N];
map<int,int> mp,mul;
vector<int> ins[N],ins1[N];

void dfs1(int u,int fa) {
    f[u]=fa;
    dep[u]=dep[fa]+1;
    fk[u]=u;
    fk1[u]=u;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs1(v,u);
        fk[u]=fk[v];
        fk1[u]=fk1[v];
    }
    while(fk[u] && dep[u]-dep[fk[u]]<k/2) fk[u]=f[fk[u]];
    while(fk1[u] && dep[u]-dep[fk1[u]]<k/2-1) fk1[u]=f[fk1[u]];
}

void dfs2(int u,int fa) {
    if(k) {
        for(int i:ins1[u]) {
            mp[a[i]-dep[i]]--;
        }
    }
    if(!fa) {
        for(int i:ins[u]) {
            int val=mul[a[i]-dep[i]];
            ans=(ans+val)%Mod;
            mul[a[i]-dep[i]]=(2*val+1)%Mod;
        }
    }
    else {
        for(int i:ins[u]) {
            ans=(ans+1ll*p2[mp[a[i]-dep[i]]]*mul[a[i]-dep[i]]%Mod)%Mod;
            mp[a[i]-dep[i]]++;
        }
    }
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs2(v,u);
    }
    if(k) {
        for(int i:ins1[u]) {
            mp[a[i]-dep[i]]++;
        }
    }
    if(!fa) {
        for(int i:ins[u]) mul[a[i]-dep[i]]=0;
    }
    else {
        for(int i:ins[u]) {
            mp[a[i]-dep[i]]--;
        }
    }
}

void solve(int rt) {
    dfs1(rt,0);
    mp.clear(),mul.clear();
    for(int i=1;i<=n;i++) ins[i].clear(),ins1[i].clear();
    for(int i=1;i<=n;i++) if(fk[i]==rt) mp[a[i]-dep[i]]=0,mul[a[i]-dep[i]]=0;
    for(int i=1;i<=n;i++) if(fk[i]) {
        if(mp.find(a[i]-dep[i])!=mp.end()) {
            ins[fk[i]].push_back(i);
            if(k) ins1[fk1[i]].push_back(i);
        }
    }
    dfs2(rt,0);
}

int main() {
    scanf("%d",&T);
    while(T--) {
        scanf("%d%d",&n,&k);
        for(int i=1;i<n;i++) {
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v),g[v].push_back(u);
        }
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=n;i++) dfs(i,0,0,dis[i]);
        ans=n;
        p2[0]=1;
        for(int i=1;i<=n;i++) p2[i]=2*p2[i-1]%Mod;
        if(k>0 || (k&1)) {
            for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ans+=abs(a[i]-a[j])==dis[i][j]+k;
        }
        else {
            k*=-1;
            for(int i=1;i<=n;i++) solve(i);
        }
        ans%=Mod;
        printf("%d\n",ans);
    }
    return 0;
}
