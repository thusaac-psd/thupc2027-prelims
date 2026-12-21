#include<bits/stdc++.h>
#define int long long
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x);
namespace FastIO{
    char buf[1<<21],*p1=buf,*p2=buf;
#define getchar() (p1==p2&&(p1=buf,p2=(p1+fread(buf,1,1<<21,stdin)))==p1?EOF:*p1++)
    template<typename T>inline T read(){T x=0,w=0;char ch=getchar();while(ch<'0'||ch>'9') w|=(ch=='-'),ch=getchar();while('0'<=ch&&ch<='9') x=x*10+(ch^'0'),ch=getchar();return w?-x:x;}
    template<typename T>inline void write(T x){if(!x) return;write<T>(x/10),putchar((x%10)^'0');}
    template<typename T>inline void print(T x){if(x>0) write<T>(x);else if(x<0) putchar('-'),write<T>(-x);else putchar('0');}
    template<typename T>inline void print(T x,char en){print<T>(x),putchar(en);}
    inline string read(){static char bufc[1<<21];int len=0;char c=getchar();while(c==' '||c=='\n'||c=='\r') c=getchar();while(c!=' '&&c!='\n'&&c!='\r'&&c!=EOF) bufc[len++]=c,c=getchar();bufc[len]='\0';return string(bufc);}
};using namespace FastIO;
const int maxn=3e5+10;
struct Dsu{
    int f[maxn];
    void init(int n){
        for(int i=1;i<=n;i++) f[i]=i;
    }
    int find(int x){
        if(f[x]!=x) f[x]=find(f[x]);
        return f[x];
    }
    bool merge(int u,int v){
        int fu=find(u),fv=find(v);
        if(fu!=fv) return f[fu]=fv,1;
        return 0;
    }
}d;
struct edge{
    int u,v,w;
}e[maxn];
int n,m,k,s,res,maxx,flg[maxn],f1[maxn],f2[maxn];
vector<int> g[maxn],gx[maxn];
void solve(){
    n=read<int>(),m=read<int>(),res=0,d.init(n+1);
    for(int i=1;i<=m;i++) e[i]={read<int>(),read<int>(),read<int>()},g[e[i].u].pb(e[i].v),gx[e[i].v].pb(e[i].u);
    s=read<int>(),k=read<int>();
    for(int i=1;i<=k;i++) flg[read<int>()]=1;
    queue<int> q;
    q.push(s),f1[s]=1;
    while(q.size()){
        int u=q.front();
        q.pop();
        for(int v:g[u]){
            if(!f1[v]) f1[v]=1,q.push(v);
        }
    }
    for(int i=1;i<=n;i++) if(flg[i]) f2[i]=1,q.push(i);
    while(q.size()){
        int u=q.front();
        q.pop();
        for(int v:gx[u]){
            if(!f2[v]) f2[v]=1,q.push(v);
        }
    }
    bool ok=0;
    for(int i=1;i<=n;i++) ok|=(flg[i]&&f1[i]);
    if(!ok) return cout<<0<<endl,void();
    vector<edge> vec;
    for(int i=1;i<=m;i++){
        if(!f1[e[i].u]||!f2[e[i].v]) continue;
        vec.pb({(flg[e[i].u]||e[i].u==s)?n+1:e[i].u,(flg[e[i].v]||e[i].v==s)?n+1:e[i].v,e[i].w});
    } 
    sort(vec.begin(),vec.end(),[](edge x1,edge x2){return x1.w>x2.w;});
    // for(edge eg:vec) cerr<<eg.u<<" "<<eg.v<<" "<<eg.w<<endl;
    for(edge eg:vec) if(!d.merge(eg.u,eg.v)) maxx=max(maxx,eg.w),res+=eg.w;
    cout<<res-maxx<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}
/*
Samples
input:

output:

THINGS TODO:
检查freopen，尤其是后缀名
检查空间
检查调试语句是否全部注释
*/