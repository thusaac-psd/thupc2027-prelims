#include<bits/stdc++.h>
#include<bits/extc++.h>
bool MemoryST;using namespace std;
typedef long long ll;typedef unsigned long long ull;
typedef unsigned short ushr;
#define mk make_pair
#define open(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define lowbit(x) ((x)&(-(x)))
#define lson l,mid,rt<<1
#define rson mid+1,r,rt<<1|1
#define BCNT __builtin_popcount
#define cost_time (1e3*clock()/CLOCKS_PER_SEC)<<"ms"
#define cost_space (abs(&MemoryST-&MemoryED)/1024.0/1024.0)<<"MB"
const int inf=0x3f3f3f3f;
const ll linf=1e18;
mt19937 rnd(random_device{}());
template<typename T>void chkmax(T&x,T y){x=max(x,y);}
template<typename T>void chkmin(T&x,T y){x=min(x,y);}
template<typename T>T abs(T x){return(x<0)?-x:x;}
const int maxn=1.5e5+5,maxm=1.5e7+5;
int n,pub_len,len[maxn];char pub_str[maxm],*s[maxn];
struct custom_hash {
    static inline uint64_t splitmix64(uint64_t x){
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    inline size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};__gnu_pbds::gp_hash_table<ull,int,custom_hash>tab;
const ull P=1e9+9,Q=998244853,me=29,ow=131;
int tot,h[maxm];struct Edge{int to,nxt;}e[maxm<<1];int head[maxm+maxn],ecnt;
inline void addEdge(int u,int v){e[++ecnt]=Edge{v,head[u]},head[u]=ecnt;}
int dfn[maxm+maxn],low[maxm+maxn],clo;bitset<maxm+maxn>vis;
int st[maxm+maxn],top;bitset<maxn>bel;bool fnd;
void dfs(int u,int lim,int d){
    if(d>(n<<1|1))assert(0);
    dfn[u]=low[u]=++clo,st[++top]=u,vis.set(u,1);
    for(int i=head[u],v;!fnd&&i;i=e[i].nxt)if((v=e[i].to)<=n||h[v-n]>=lim){
        if(!dfn[v])dfs(v,lim,d+1),chkmin(low[u],low[v]);
        else if(vis.test(v))chkmin(low[u],dfn[v]);
    }if(!fnd&&dfn[u]==low[u]){
        do{vis.reset(st[top]);if(st[top]<=n)bel.set(st[top]);}while(st[top--]!=u);
        fnd=1;return;
    }
}inline bool chk(int lim){
    vis.reset(),bel.reset(),memset(dfn+1,0,tot<<2ul),clo=fnd=0,dfs(1,lim,0);
    for(int i=1;i<=n;i++)if(!dfn[i]||!bel.test(i))return 0;
    return 1;
}
bool MemoryED;int main(){
    // cerr<<cost_space<<'\n';
    scanf("%d",&n),tot=n;int R=inf;ull f,g,msk,p,q;for(int i=1;i<=n;i++){
        scanf("%s",(s[i]=pub_str+pub_len)+1),pub_len+=(len[i]=strlen(s[i]+1)),chkmin(R,len[i]);
        f=0,g=0;for(int j=1;j<=len[i];j++){
            f=(f*me+s[i][j]-'a'+1)%P,g=(g*ow+s[i][j]-'a'+1)%Q;
            if(tab.find(msk=f<<32|g)==tab.end())addEdge(tab[msk]=++tot,i),h[tot-n]=j;
            else addEdge(tab[msk],i);
        }
    }for(int i=1;i<=n;i++){
        f=0,g=0,p=1,q=1;for(int j=len[i];j;j--){
            f=(f+p*(s[i][j]-'a'+1))%P,g=(g+q*(s[i][j]-'a'+1))%Q,(p*=me)%=P,(q*=ow)%=Q;
            if(tab.find(msk=f<<32|g)!=tab.end())addEdge(i,tab[msk]);
        }
    }int ans=0;tab.clear();for(int L=1;L<=R;){
        int mid=(L+R)>>1;
        if(chk(mid))ans=mid,L=mid+1;
        else R=mid-1;
    }printf("%d\n",ans);
    return 0;
}
/*
4
abcd
cdxab
cdyab
cdzab
*/