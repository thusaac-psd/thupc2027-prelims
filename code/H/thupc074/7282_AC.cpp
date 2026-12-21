#include<bits/stdc++.h>
bool MemoryST;using namespace std;
typedef long long ll;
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
#if(defined(_WIN32)||defined(_WIN64))
#define fread _fread_nolock
#define fwrite _fwrite_nolock
#else
#define fread fread_unlocked
#define fwrite fwrite_unlocked
#endif
#define SuperIO
namespace FastIO_SuperGetcharPutchar{
    const int LENGTH=1<<21;
    char ibuf[LENGTH],obuf[LENGTH],*p1,*p2,*p3=obuf,*p4=obuf+LENGTH-1; 
    inline void sp_flush(){fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
    inline char sp_getchar(){
        if(p1==p2){
            p2=(p1=ibuf)+fread(ibuf,1,LENGTH,stdin);
            return p1==p2?EOF:*p1++;
        } return *p1++;
    } inline void sp_putchar(const char &x){*p3++=x;if(p3==p4)sp_flush();}
    struct FLUSH{~FLUSH(){sp_flush();}}HSULF;
}
#define getchar FastIO_SuperGetcharPutchar::sp_getchar
#define putchar FastIO_SuperGetcharPutchar::sp_putchar
#ifndef SuperIO
    #if(defined(_WIN32)||defined(_WIN64))
    #define getchar _getchar_nolock
    #define putchar _putchar_nolock
    #else
    #define getchar getchar_unlocked
    #define putchar putchar_unlocked
    #endif
#endif
namespace FastIO_Plus{
    inline int read(){
        char c=getchar();int f=1;for(;c<'0'||c>'9';c=getchar())if(c=='-')f=-f;
        int s=0;for(;c>='0'&&c<='9';c=getchar())s=(s<<1)+(s<<3)+(c^48);
        return s*f;
    }inline ll lread(){
        char c=getchar();int f=1;for(;c<'0'||c>'9';c=getchar())if(c=='-')f=-f;
        ll s=0;for(;c>='0'&&c<='9';c=getchar())s=(s<<1)+(s<<3)+(c^48);
        return s*f;
    }inline void read(char&c){c=getchar();}
#ifndef SuperIO
    inline void read(float&x){scanf("%f",&x);}
    inline void read(double&x){scanf("%lf",&x);}
    inline void read(long double&x){scanf("%Lf",&x);}
#endif
    inline void read(char*s){
        int n=0;for(char c=getchar();c!=EOF&&c!='\n'&&c!=' ';c=getchar())s[n++]=c;
        s[n]='\0';
    }template<typename T>inline void read(T&x){
        char c=getchar();T f=T(1);
        for(;c<'0'||c>'9';c=getchar())if(c=='-')f=T(-1);
        for(x=T(0);c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);x=f*x;
    }template<typename T,typename...Arp>inline void read(T&x,Arp&...arp){read(x),read(arp...);}
    const int LENGTH=(1<<7);char stk[LENGTH];int top;
    inline void write(const char&c){putchar(c);}
    inline void write(const char*s){int len=strlen(s);for(register int i=0;i<len;i++)putchar(s[i]);}
    template<typename T>inline void write(T val){
        if(val==0)return putchar('0'),void(0);
        if(val<0)putchar('-'),val=-val;
        for(top=0;val>0;stk[top++]=val%10+'0',val/=10);
        for(;top;putchar(stk[--top]));
    }template<typename T,typename...Arp>inline void write(T x,Arp...arp){write(x),write(arp...);}
}using namespace FastIO_Plus;
const int maxn=2e6+5;
int T,n,a[maxn];struct Edge{int to,nxt;}e[maxn<<1];int head[maxn],ecnt;
inline void addEdge(int u,int v){e[++ecnt]=Edge{v,head[u]},head[u]=ecnt;}
ll f[maxn],g[maxn],ans;
void dfs(int u,int fa){
    f[u]=g[u]=abs(a[u]);
    for(int i=head[u],v;i;i=e[i].nxt)
        if((v=e[i].to)!=fa){
            dfs(v,u),f[v]+=abs(a[u]-a[v]);
            if(f[v]>f[u])g[u]=f[u],f[u]=f[v];
            else chkmax(g[u],f[v]);
        }
    chkmax(ans,f[u]+g[u]>>1);
}
bool MemoryED;int main(){
    for(read(T);T--;){
        read(n);for(int i=1;i<=n;i++)head[i]=0,read(a[i]);
        ecnt=0;for(int i=1,u,v;i<n;i++)read(u,v),addEdge(u,v),addEdge(v,u);
        ans=-linf,dfs(1,0),printf("%lld\n",ans);
    }
    return 0;
}