#pragma GCC optimize(2,3,"Ofast","inline","unroll-loops")
#pragma GCC target("avx")
#include <bits/stdc++.h>
// #include <bits/extc++.h>
// using namespace __gnu_pbds;
// #define unordered_map gp_hash_table
using namespace std;
const int N=2e3+10;
const int Mod=1e9+7;
typedef long long ll;

int qpow(int x,ll y) {
    int z=1;
    for(;y;y>>=1) {
        if(y&1) z=1ll*z*x%Mod;
        x=1ll*x*x%Mod;
    }
    return z;
}

int T;
int n,k;
int inv[N];
vector<int> g[N];
int dis[N][N];
int a[N];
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
unordered_map<int,int> mp,mul;
unordered_map<int,int> cnt[N];
vector<int> ins[N],ins1[N];
int ps[N];

void dfs1(int u,int fa) {
    f[u]=fa;
    dep[u]=dep[fa]+1;
    ps[dep[u]]=u;
    fk[u]=0;
    fk1[u]=u;
    if(dep[u]>k/2) fk[u]=ps[dep[u]-k/2];
    if(dep[u]>k/2-1 && k) fk1[u]=ps[dep[u]-k/2+1];
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs1(v,u);
    }
}

void change(int x,int y,int val) {
    int mm=inv[cnt[y][x]+1];
    cnt[y][x]+=val;
    mm=1ll*mm*(cnt[y][x]+1)%Mod;
    mul[x]=1ll*mul[x]*mm%Mod;
}

void dfs2(int u,int fa) {
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(a[i]-dep[i],fk1[i],-1);
        }
    }
    unordered_map<int,unordered_map<int,int> > cntt,cnttt;
    if(!fa) {
        for(int i:ins[u]) {
            // printf(" %d %d\n",u,i);
            int val=mul[a[i]-dep[i]];
            val=1ll*val*inv[cnt[fk1[i]][a[i]-dep[i]]+1]%Mod;
            ans=(ans+val-1)%Mod;
            change(a[i]-dep[i],fk1[i],1);
            // printf(" ans:%d\n",ans);
        }
    }
    else {
        for(int i:ins[u]) cntt[a[i]-dep[i]][fk1[i]]++,cnttt[fk1[i]][a[i]-dep[i]]++;
        for(auto i:cntt) {
            int val=1;
            for(auto j:i.second) val=1ll*val*(j.second+1)%Mod;
            ans=(ans+1ll*(val-1)*(mul[i.first]-1)%Mod*mp[i.first]%Mod)%Mod;
            // printf("%d:ans:%d\n",i.first,ans);
            mp[i.first]=1ll*mp[i.first]*val%Mod;
        }
    }
    for(int v:g[u]) {
        if(v==fa) continue;
        if(cnttt.find(v)!=cnttt.end()) {
            for(auto i:cnttt[v]) {
                mp[i.first]=1ll*mp[i.first]*inv[i.second+1]%Mod;
            }
        }
        dfs2(v,u);
        if(cnttt.find(v)!=cnttt.end()) {
            for(auto i:cnttt[v]) {
                mp[i.first]=1ll*mp[i.first]*(i.second+1)%Mod;
            }
        }
    }
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(a[i]-dep[i],fk1[i],1);
        }
    }
    if(!fa) {
        for(int i:ins[u]) change(a[i]-dep[i],fk1[i],-1);
    }
    else {
        for(auto i:cntt) {
            int val=1;
            for(auto j:i.second) val=1ll*val*inv[j.second+1]%Mod;
            mp[i.first]=1ll*mp[i.first]*val%Mod;
        }
    }
}

void solve(int rt) {
    // printf("solve:%d\n",rt);
    dfs1(rt,0);
    // for(int i=1;i<=n;i++) printf("%d ",a[i]-dep[i]);printf("\n");
    mp.clear(),mul.clear();
    for(int i=0;i<=n;i++) ins[i].clear(),ins1[i].clear(),cnt[i].clear();
    for(int i=1;i<=n;i++) if(fk[i]==rt) mp[a[i]-dep[i]]=mul[a[i]-dep[i]]=1;
    for(int i=1;i<=n;i++) if(fk[i]) {
        if(mp.find(a[i]-dep[i])!=mp.end()) {
            ins[fk[i]].push_back(i);
            if(k) ins1[fk1[i]].push_back(i);
        }
    }
    dfs2(rt,0);
    mp.clear(),mul.clear();
    for(int i=0;i<=n;i++) ins[i].clear(),ins1[i].clear(),cnt[i].clear();
    // printf("ans:%d\n",ans);
}

int main() {
    scanf("%d",&T);
    for(int i=1;i<N;i++) inv[i]=qpow(i,Mod-2);
    while(T--) {
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++) g[i].clear();
        for(int i=1;i<n;i++) {
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v),g[v].push_back(u);
        }
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=n;i++) dfs(i,0,0,dis[i]);
        ans=n;
        if(k>0 || (k&1)) {
            for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ans+=abs(a[i]-a[j])==dis[i][j]+k;
        }
        else {
            k*=-1;
            for(int i=1;i<=n;i++) solve(i);
        }
        ans%=Mod;
        ans=(ans+Mod)%Mod;
        printf("%d\n",ans);
    }
    return 0;
}
