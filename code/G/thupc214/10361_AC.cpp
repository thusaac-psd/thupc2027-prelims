#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define vint std::vector<int>
#define vpair std::vector<pii>
#define eb emplace_back
#define all(x) (x).begin(),(x).end()
#define SZ(x) (x).size()
#define debug(...) fprintf(stderr,##__VA_ARGS__)

template<typename T>
void read(T &x){
    x=0;
    int f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9') x=x*10+(int)(c-'0'),c=getchar();
    x*=f;
}

std::stack<char>st;
template<typename T>
void print(T x){
    if(x==0) putchar('0');
    if(x<0) putchar('-'),x=-x;
    while(st.size()) st.pop();
    while(x) st.push((char)('0'+x%10)),x/=10;
    while(st.size()) putchar(st.top()),st.pop();
}

template<typename T>
void printsp(T x){
    print(x),putchar(' ');
}

template<typename T>
void println(T x){
    print(x),putchar('\n');
}

template<typename T,typename I>
bool chkmin(T &a,I b){
    if(a>b) return a=b,1;
    return 0;
}

template<typename T,typename I>
bool chkmax(T &a,I b){
    if(a<b) return a=b,1;
    return 0;
}

template<typename T,typename I>
void addedge(std::vector<I>*vec,T u,T v){
    vec[u].push_back(v);
}

template<typename T,typename I,typename K>
void addedge(std::vector<K>*vec,T u,T v,I w){
    vec[u].push_back({v,w});
}

template<typename T,typename I>
void addd(std::vector<I>*vec,T u,T v){
    addedge(vec,u,v),addedge(vec,v,u);
}

template<typename T,typename I,typename K>
void addd(std::vector<K>*vec,T u,T v,I w){
    addedge(vec,u,v,w),addedge(vec,v,u,w);
}

bool Mbe;

const int inf=1e18,MOD1=998244353,MOD2=1e9+7;

const int maxn=3e5+10;

int n,m,to[maxn],ans,c0[maxn],c1[maxn],S,T,qs,tot;
struct edge{
    int u,v,w;
}b[maxn];

vint e[maxn],f[maxn],a[maxn];

void dfs0(int p){
    if(c0[p])return;
    c0[p]=1;
    for(int i:e[p])dfs0(i);
}
void dfs1(int p){
    if(c1[p])return;
    c1[p]=1;
    for(int i:f[p])dfs1(i);
}

int go(int x){return to[x]==x?x:to[x]=go(to[x]);}
bool merge(int x,int y){
    x=go(x),y=go(y);
    if(x==y)return 0;
    to[x]=y;
    return 1;
}

bool Men;

signed main(){
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    read(n),read(m);
    for(int i=1;i<=m;i++)read(b[i].u),read(b[i].v),read(b[i].w),tot+=b[i].w,e[b[i].u].eb(b[i].v),f[b[i].v].eb(b[i].u);
    read(S),read(qs);
    T=n+1;
    vint Q;
    for(int i=1,x;i<=qs;i++)read(x),e[x].eb(T),f[T].eb(x),Q.eb(x);
    dfs0(S);
    dfs1(T);
    assert(c0[S]&&c1[S]&&c0[T]&&c1[T]);
    for(int i=1;i<=n+1;i++)to[i]=i;
    for(int i:Q)if(c0[i]&&c1[i])merge(i,T);
    std::sort(b+1,b+m+1,[](edge x,edge y)->bool{return x.w>y.w;});
    for(int i=1;i<=m;i++)if(c0[b[i].u]&&c1[b[i].u]&&c0[b[i].v]&&c1[b[i].v]){
        // debug("merge %lld %lld\n",b[i].u,b[i].v);
        if(merge(b[i].u,b[i].v))ans+=b[i].w;
    }else ans+=b[i].w;
    println(tot-ans);
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}