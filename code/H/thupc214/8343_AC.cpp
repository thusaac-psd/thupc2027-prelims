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

const int maxn=2e6+10;

int T,n,v[maxn],f0[maxn],f1[maxn],g0[maxn],g1[maxn],o0[maxn],o1[maxn],ans;
vint a[maxn];

void dfs(int p,int fa){
    f0[p]=f1[p]=0;
    for(int i:a[p])if(i!=fa)dfs(i,p),chkmax(f0[p],f0[i]),chkmax(f1[p],f1[i]);
    int nv=v[p]+f1[p]-f0[p];
    if(nv>0)f0[p]+=nv;
    else f1[p]-=nv;
}
void merge(int f0,int f1,int g0,int g1){
    chkmin(ans,std::max(f0,g0)+std::max(f1,g1));
}
void dfs1(int p,int fa,int g0,int g1){
    // debug("p=%lld f0=%lld f1=%lld g0=%lld g1=%lld\n",p,f0[p],f1[p],g0,g1);
    if(fa){
        merge(f0[p],f1[p],g0,g1);
    }
    // int h0=g0,h1=g1;
    // for(int i:a[p])if(i!=fa)h0+=f0[i],h1+=f1[i];
    int e0=0,e1=0;
    std:reverse(all(a[p]));
    for(int i:a[p])if(i!=fa){
        o0[i]=e0,o1[i]=e1;
        chkmax(e0,f0[i]),chkmax(e1,f1[i]);
    }
    e0=e1=0;
    std::reverse(all(a[p]));
    for(int i:a[p])if(i!=fa){
        // int p0=h0-f0[i],p1=h1-f1[i];
        int p0=g0,p1=g1;
        chkmax(p0,e0),chkmax(p1,e1);
        chkmax(p0,o0[i]),chkmax(p1,o1[i]);
        // debug("p0=%lld p1=%lld\n",p0,p1);
        // for(int j:a[p])if(i!=j&&j!=fa)chkmax(p0,f0[j]),chkmax(p1,f1[j]);
        int nv=v[p]+p1-p0;
        if(nv>0)dfs1(i,p,p0+nv,p1);
        else dfs1(i,p,p0,p1-nv);
        chkmax(e0,f0[i]),chkmax(e1,f1[i]);
    }
}

bool Men;

signed main(){
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    read(T);
    while(T--){
        read(n);
        for(int i=1;i<=n;i++)read(v[i]),a[i].clear();
        for(int i=1,u,v;i<n;i++)read(u),read(v),addd(a,u,v);
        if(n==1){
            if(v[1]>0)println(v[1]);
            else println(-v[1]);
            continue;
        }
        ans=inf;
        dfs(1,0);
        dfs1(1,0,0,0);
        println(ans);
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}