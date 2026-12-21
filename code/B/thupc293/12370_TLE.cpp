#pragma GCC optimize(3,"inline")
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx,avx2")
#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define mkp make_pair
#define pb emplace_back
#define popcnt __builtin_popcountll
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
ll rng(ll x,ll y){ return x+rnd()%(y-x+1); }
const ull mod = (ull)1e16 + 2137, base = 131;
inline ll read(){
    ll x=0, f=1; int ch=getchar();
    while(ch<'0' || ch>'9') { if(ch=='-') f=-1; ch=getchar(); }
    while(ch>='0' && ch<='9') x=x*10+ch-'0', ch=getchar();
    return x*f;
}
inline int lg2(int x){ return 31^__builtin_clz(x); }
inline ll lg2(ll x){ return 63^__builtin_clzll(x); }
template<typename T>inline void addmod(T &x){ if(x >= mod) x -= mod; }
template<typename T>inline void chkmax(T &a,T b){ a=max(a,b); }
template<typename T>inline void chkmin(T &a,T b){ a=min(a,b); }
const int M = 1.6e7;

int n,cnt;
gp_hash_table<ull,int>mp;

string _s[150005],s[150005];
ull pw[M];

int len[M];

struct Edge{
    int to,nxt;
}e[2*M];
int hd[M], tot;

void add(int u,int v){
    e[++tot].to=v;
    e[tot].nxt=hd[u];
    hd[u]=tot;
}
bitset<M>ban,vis,vis2;
int dfn[M],low[M],tim,stk[M],bel[150005],tp,colt;

void tarjan(int x){
    dfn[x]=low[x]=++tim;
    stk[++tp]=x; vis[x]=1;

    for(int i=hd[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(ban[y])continue;
        if(!dfn[y]){
            tarjan(y);
            chkmin(low[x],low[y]);
        }else if(vis[y])
            chkmin(low[x],dfn[y]);
    }
    if(low[x]==dfn[x]){
        ++colt;
        do{
            int t=stk[tp];
            vis[t]=0;
            if(t<=n)bel[t]=colt;
        }while(stk[tp--]!=x);
    }
}

int seq[150005],tl;
int id[M];

ull hs1[150005],hs2[150005];
int p[150005];

bool check(int x){
    for(int i=n+1;i<=cnt;i++)ban[i]=(len[i]<x);
    fill(dfn+1,dfn+cnt+1,0);
    vis.reset();
    tim=tp=colt=0;
    for(int i=1;i<=cnt;i++)if(!ban[i] && !dfn[i]){
        tarjan(i);
    }
    tl=0;
    for(int i=2;i<=n;i++)
        if(bel[i]!=bel[i-1])return false;
    return true;
}
void procedure(){
    cin>>n;
    pw[0]=1;
    for(int i=1;i<M;i++)pw[i]=pw[i-1]*base%mod;
    int mn=M;
    for(int i=1;i<=n;i++)cin>>_s[i],chkmin(mn,(int)_s[i].size()),p[i]=i;
    sort(p+1,p+n+1,[](const auto&x,const auto&y){return _s[x].size()>_s[y].size();});
    for(int i=1;i<=n;++i)swap(_s[p[i]],s[i]),hs1[i]=hs2[i]=0;
    cnt=n;
    for(int l=1;l<=s[1].size();++l){
        for(int i=1;i<=n&&s[i].size()>=l;++i){
            hs1[i]=(hs1[i]*base+s[i][l-1])%mod;
            auto it=mp.find(hs1[i]);
            if(it==mp.end())len[mp[hs1[i]]=++cnt]=l,add(cnt,i);
            else add(it->second,i);
        }
        for(int i=1;i<=n&&s[i].size()>=l;++i){
            hs2[i]=(hs2[i]+s[i][s[i].size()-l]*pw[l-1])%mod;
            auto it=mp.find(hs2[i]);
            if(it!=mp.end())add(i,it->second);
        }
        gp_hash_table<ull,int>().swap(mp);
    }
    int L=1,R=mn,ans=0;
    while(L<=R){
        int M=(L+R)>>1;
        if(check(M)){
            ans=M;
            L=M+1;
        }else
            R=M-1;
    }
    printf("%d\n",ans);
}
int main(){
    #ifdef LOCAL
        assert(freopen("test.in","r",stdin));
        assert(freopen("test.out","w",stdout));
    #endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    ll T=1;
    // math_init();
    while(T--) procedure();
    return 0;
}