#include <bits/stdc++.h>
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
map<int,int> mp,mul,ss;
map<int,map<int,int> > cnt;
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

void change(int x,int y,int val) {
    // printf("change:%d %d %d\n",x,y,val);
    if(!ss[x]) mul[x]=1;
    int mm=inv[cnt[x][y]+1];
    cnt[x][y]+=val;
    ss[x]+=val;
    mm=1ll*mm*(cnt[x][y]+1)%Mod;
    mul[x]=1ll*mul[x]*mm%Mod;
    if(!ss[x]) mul[x]=0;
}

void dfs2(int u,int fa) {
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(a[i]-dep[i],fk1[i],-1);
            else mp[a[i]-dep[i]]--;
        }
    }
    if(!fa) {
        for(int i:ins[u]) {
            // printf("%d %d %d\n",u,i,fk1[i]);
            int val=mul[a[i]-dep[i]];
            // printf("  %d %d\n",val,cnt[a[i]-dep[i]][fk1[i]]);
            val=1ll*val*inv[cnt[a[i]-dep[i]][fk1[i]]+1]%Mod;
            if(ss[a[i]-dep[i]]) ans=(ans+val-1)%Mod;
            change(a[i]-dep[i],fk1[i],1);
            // printf("ans:%d\n",ans);
        }
    }
    else {
        map<int,map<int,int> > cntt;
        for(int i:ins[u]) cntt[a[i]-dep[i]][fk1[i]]++;
        for(auto i:cntt) {
            int val=1;
            for(auto j:i.second) val=1ll*val*(j.second+1)%Mod;
            // printf("%d:%d %d\n",i.first,val,mul[i.first]);
            if(ss[i.first]) ans=(ans+1ll*(val-1)*(mul[i.first]-1)%Mod*p2[mp[i.first]]%Mod)%Mod;
        }
        for(int i:ins[u]) {
            // printf("%d %d\n",u,i);
            mp[a[i]-dep[i]]++;
        }
    }
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs2(v,u);
    }
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(a[i]-dep[i],fk1[i],1);
            else mp[a[i]-dep[i]]++;
        }
    }
    if(!fa) {
        for(int i:ins[u]) change(a[i]-dep[i],fk1[i],-1);
    }
    else {
        for(int i:ins[u]) mp[a[i]-dep[i]]--;
    }
}

void solve(int rt) {
    // printf("solve:%d\n",rt);
    dfs1(rt,0);
    // for(int i=1;i<=n;i++) printf("%d ",fk[i]);printf("\n");
    // for(int i=1;i<=n;i++) printf("%d ",fk1[i]);printf("\n");
    mp.clear(),mul.clear(),ss.clear(),cnt.clear();
    for(int i=1;i<=n;i++) ins[i].clear(),ins1[i].clear();
    for(int i=1;i<=n;i++) if(fk[i]==rt) mp[a[i]-dep[i]]=mul[a[i]-dep[i]]=0;
    for(int i=1;i<=n;i++) if(fk[i]) {
        if(mp.find(a[i]-dep[i])!=mp.end()) {
            ins[fk[i]].push_back(i);
            if(k) ins1[fk1[i]].push_back(i);
        }
    }
    dfs2(rt,0);
    // printf(" %d\n",ans);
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
