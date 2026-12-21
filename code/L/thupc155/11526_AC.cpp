#pragma GCC optimize(2,3,"Ofast","inline","unroll-loops")
#pragma GCC target("avx")
#include <bits/stdc++.h>
// #include <bits/extc++.h>
// using namespace __gnu_pbds;
// #define unordered_map gp_hash_table
// #define unordered_map map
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

struct Barrett{
    ll m,p;

    void init(int pp) {
        m=((__int128)1<<64)/pp;
        p=pp; 
    }

    ll operator()(ll x) {
        return x-((__int128(x)*m)>>64)*p;
    }
}mod;

int T;
int n,k;
int inv[N];
vector<int> g[N];
int dis[N][N];
int a[N];
__int128 ans;

void dfs(int u,int fa,int d,int *dis) {
    dis[u]=d;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u,d+1,dis);
    }
}

int f[N],dep[N];
int fk[N],fk1[N];
int col[N];
int mp[N],mul[N],cnt[N][N];
unordered_map<int,int> cnttt[N];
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

void Mul(int &x,int y){
    if(y==1) return ;
    x=mod(1ll*x*y);
}

void change(int x,int y,int val) {
    int mm=inv[cnt[y][x]+1];
    cnt[y][x]+=val;
    mm=mod(1ll*mm*(cnt[y][x]+1));
    Mul(mul[x],mm);
}

void dfs2(int u,int fa) {
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(col[i],fk1[i],-1);
        }
    }
    unordered_map<int,unordered_map<int,int> > cntt;
    vector<pair<int,int> > cng;
    if(!fa) {
        for(int i:ins[u]) {
            // printf(" %d %d\n",u,i);
            int val=mul[col[i]];
            ans+=1ll*val*inv[cnt[fk1[i]][col[i]]+1]-1;
            change(col[i],fk1[i],1);
            // printf(" ans:%d\n",(int)ans);
        }
    }
    else {
        for(int i:ins[u]) cntt[col[i]][fk1[i]]++,cnttt[fk1[i]][col[i]]++;
        for(auto i:cntt) {
            int val=1,vi=1;
            for(auto j:i.second) val=mod(1ll*val*(j.second+1)),vi=mod(1ll*vi*inv[j.second+1]);
            int &vv=mp[i.first];
            ans+=(__int128)(val-1)*(mul[i.first]-1)*vv;
            // printf("%d:ans:%d\n",i.first,(int)ans);
            vv=mod(1ll*vv*val);
            cng.push_back({i.first,vi});
        }
    }
    for(int v:g[u]) {
        if(v==fa) continue;
        for(auto i:cnttt[v]) {
            // printf("%d->%d:%d %d\n",u,v,i.first,i.second);
            Mul(mp[i.first],inv[i.second+1]);
        }
        dfs2(v,u);
        for(auto i:cnttt[v]) {
            Mul(mp[i.first],(i.second+1));
        }
    }
    if(k) {
        for(int i:ins1[u]) {
            if(!f[fk[i]]) change(col[i],fk1[i],1);
        }
    }
    if(!fa) {
        for(int i:ins[u]) change(col[i],fk1[i],-1);
    }
    else {
        for(int i:ins[u]) cnttt[fk1[i]].clear();
        for(auto i:cng) {
            Mul(mp[i.first],i.second);
        }
    }
}

const int PM=1e7+7;

struct edg{
    int to,nxt,w;
}edge[N];

int cc,head[PM];

int query(int w) {
    int u=(w%PM+PM)%PM;
    for(int i=head[u];i;i=edge[i].nxt) {
        if(edge[i].to==w) return edge[i].w;
    }
    return 0;
}

void add(int v,int w) {
    int u=(w%PM+PM)%PM;
    edge[++cc]={w,head[u],v},head[u]=cc;
}

void solve(int rt) {
    // printf("solve:%d\n",rt);
    dfs1(rt,0);
    int tot=0;
    cc=0;
    for(int i=1;i<=n;i++) if(fk[i]==rt) {
        col[i]=query(a[i]-dep[i]);
        if(!col[i]) {
            col[i]=++tot;
            add(tot,a[i]-dep[i]);
        }
    }
    for(int i=1;i<=n;i++) if(fk[i]!=rt) {
        col[i]=query(a[i]-dep[i]);
    }
    for(int i=1;i<=n;i++) if(fk[i]==rt) {
        int x=((a[i]-dep[i])%PM+PM)%PM;
        head[x]=0;
    }
    // for(int i=1;i<=n;i++) printf("%d ",col[i]);printf("\n");
    for(int i=1;i<=tot;i++) mp[i]=mul[i]=0;
    for(int i=0;i<=n;i++) ins[i].clear(),ins1[i].clear(),cnttt[i].clear();
    for(int i=1;i<=n;i++) if(fk[i]==rt && col[i]) mp[col[i]]=mul[col[i]]=1;
    for(int i=1;i<=n;i++) if(fk[i] && col[i]) {
        if(mp[col[i]]==1) {
            ins[fk[i]].push_back(i);
            if(k) ins1[fk1[i]].push_back(i);
        }
    }
    dfs2(rt,0);
    // printf("ans:%d\n",(int)ans);
}

int main() {
    mod.init(Mod);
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
        printf("%d\n",(int)ans);
    }
    return 0;
}
