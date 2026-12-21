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
const int maxn=2e6+10;
int n,a[maxn],f[maxn][2];
vector<int> g[maxn];
void upd(int &x,int &y,int val){
    y=max(y,val),((x<y)&&(x^=y^=x^=y));
}
void dfs(int u,int fa){
    int max1=0,max2=0;
    for(int v:g[u]) if(v!=fa) dfs(v,u),upd(max1,max2,f[v][0]),upd(max1,max2,f[v][1]);
    f[u][0]=max1+max(max(0ll,a[u])-max(0ll,a[fa]),max(0ll,-a[u])-max(0ll,-a[fa]));
    f[u][1]=max2+min(max(0ll,a[u])-max(0ll,a[fa]),max(0ll,-a[u])-max(0ll,-a[fa]));
}
void solve(){
    n=read<int>();
    for(int i=1;i<=n;i++) a[i]=read<int>();
    for(int i=1,u,v;i<n;i++) u=read<int>(),v=read<int>(),g[u].pb(v),g[v].pb(u);
    dfs(1,0),cout<<max(0ll,f[1][0])+max(0ll,f[1][1])<<endl;
    for(int i=1;i<=n;i++) g[i].clear();
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=read<int>();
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