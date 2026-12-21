#include <bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define pr putchar(10)
#define fi first
#define se second
#define pp putchar(' ')
#define pii pair<ll,ll>
#define tri tuple<ll,ll,ll>
#define gt(k,x) (get<k>(x))
#define pdi pair<double,ll>
#define mem(aa,bb) memset(aa,bb,sizeof(aa))
#define fo(a,i,b) for(ll i = (a) ; i <= (b) ; ++ i )
#define Fo(a,i,b) for(ll i = (a) ; i >= (b) ; -- i )
#define pb push_back
#define reg register
#define eb emplace_back
#define bct __builtin_popcount 
#define mk make_pair
#define IT iterator
#define all(x) x.begin(),x.end()
#define lbd lower_bound
#define ubd upper_bound
#define lowbit(x) ((x)&(-(x)))
#define gb(x,i) (((x)>>i)&1)
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)
//#pragma GCC optimize(2)
using namespace std;
bool ST;

typedef long long i64;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned long long ull;
typedef __int128 i128;
typedef __uint128_t u128;
typedef double db;

// typedef int ll;
typedef long long ll;
// typedef __int128 ll;

// #define getchar getchar_unlocked
// #define putchar putchar_unlocked

const ll mod=1e9+7;
template <class T> inline bool ckmn(T &a,T b){return a>b?a=b,1:0;}
template <class T> inline bool ckmx(T &a,T b){return a<b?a=b,1:0;}
template <class T> inline void _A(T &x,T y){x=(x+y>=mod?x+y-mod:x+y);}
template <class T> inline void _M(T &x,T y){x=1ll*x*y%mod;}
template <class T> inline T A_(T x,T y){return (x+y>=mod?x+y-mod:x+y);}
template <class T> inline T M_(T x,T y){return 1ll*x*y%mod;}
template <class T> inline void read(T &s)
{
   s=0;reg int f=1;reg char c=getchar();while(!isdigit(c)){if(c=='-')f=-1;c=getchar();}
   while(isdigit(c))s=(s<<3)+(s<<1)+(c^48),c=getchar();s*=f;return;
}
template <class T> inline void wr(T x)
{
   if(x<0)putchar('-'),x=-x;int buf[21],top=0;while(x)buf[++top]=x%10,x/=10;
   if(!top)buf[++top]=0;while(top)putchar(buf[top--]^'0');return;
}
template <class T, class ...A> inline void read(T &x,A &...a){read(x);read(a...);}
template <class T, class ...A> inline bool ckmn(T &x,T y,A ...a){return ckmn(x,y)|ckmn(x,a...);}
template <class T, class ...A> inline bool ckmx(T &x,T y,A ...a){return ckmx(x,y)|ckmx(x,a...);}
template <class T, class ...A> inline void _A(T &x,T y,A ...a){_A(x,y),_A(x,a...);}
template <class T, class ...A> inline void _M(T &x,T y,A ...a){_M(x,y),_M(x,a...);}
template <class T, class ...A> inline T A_(T x,T y,A ...a){return A_(A_(x,y),a...);}
template <class T, class ...A> inline T M_(T x,T y,A ...a){return M_(M_(x,y),a...);}

const ll _N=1e6+5;ll Pre[_N],Inv[_N];
inline ll qpow(ll a,ll b){return !b?1ll:M_(1ll*qpow(M_(a,a),b>>1ll),((b&1ll)?a:1ll));}
inline ll C(ll n,ll m){return (n<m||n<0||m<0)?0ll:M_(Pre[n],Inv[m],Inv[n-m]);}
inline void InitC(ll n){Pre[0]=1;fo(1,i,n) Pre[i]=M_(Pre[i-1],i);Inv[n]=qpow(Pre[n],mod-2);Fo(n-1,i,1) Inv[i]=M_(Inv[i+1],(i+1));Inv[0]=1;}

const ll N=1e6+5,M=1e5+5;
ll n,P,Q,a[N],_q[N],_p[N],b[105][105],x[105][105],y[105][105],f[105][105],S;vector<ll> c[105][105];
inline void solve()
{
    read(n);fo(1,i,n) read(a[i]),S+=a[i];
    P=0,Q=0;fo(1,i,n)
    {
        if(S%a[i]!=0) return printf("No\n"),void();
        ll r=S/a[i],c1=0,c2=0;
        while(r%2==0) ++c1,r/=2;
        while(r%3==0) ++c2,r/=3;
        if(r!=1) return printf("No\n"),void();
        _p[i]=c1,_q[i]=c2,ckmx(P,c1),ckmx(Q,c2);
    }fo(1,i,n) ++b[_p[i]][_q[i]],c[_p[i]][_q[i]].pb(i);
    Fo(P+Q,_,1) for(ll p=max(0ll,_-Q),q=_-p;p<=min(P,_);++p,--q)
    {
        // deb(p,q,_,b[p][q],x[p+1][q],y[p][q+1]);
        ll s=b[p][q]+x[p+1][q]+y[p][q+1];
        if(!p){if(s%3!=0) return printf("No\n"),void();y[0][q]=s/3;}
        else if(!q){if(s%2!=0) return printf("No\n"),void();x[p][0]=s/2;}
        else y[p][q]=s&1,x[p][q]=(s-3*y[p][q])/2;
    }
    Fo(Q,q,1) fo(1,p,P)
    {
        ll d=f[p][q+1]-x[p][q];
        f[p][q]=max((d>0?(d+2)/3:d/3),2*f[p-1][q]-y[p-1][q]);
        if(f[p][q]>n) return printf("No\n"),void();
    }
    fo(0,p,P) fo(0,q,Q)
    {
        if(p>=1) x[p][q]+=3*f[p][q]-f[p][q+1];
        if(q>=1) y[p][q]+=-2*f[p][q]+f[p+1][q];
        if(x[p][q]<0||y[p][q]<0) return printf("No\n"),void();
    }vector<array<ll,4>> ans;
    Fo(P+Q,_,1) for(ll p=max(0ll,_-Q),q=_-p;p<=min(P,_);++p,--q)
    {
        while(x[p][q]--)
        {
            ll u=c[p][q].back();c[p][q].pop_back();
            ll v=c[p][q].back();c[p][q].pop_back();
            ans.pb({2,u,v,0}),c[p-1][q].pb(min(u,v));
        }
        while(y[p][q]--)
        {
            ll u=c[p][q].back();c[p][q].pop_back();
            ll v=c[p][q].back();c[p][q].pop_back();
            ll w=c[p][q].back();c[p][q].pop_back();
            ans.pb({3,u,v,w}),c[p][q-1].pb(min({u,v,w}));
        }
    }printf("Yes\n");wr(ans.size()),pr;
    for(auto [op,x,y,z]:ans) 
        if(op==2) wr(2),pp,wr(x),pp,wr(y),pr;
        else wr(3),pp,wr(x),pp,wr(y),pp,wr(z),pr;
}
inline void cls(){fo(0,i,P+1) fo(0,j,Q+1) b[i][j]=x[i][j]=y[i][j]=f[i][j]=0,c[i][j].clear();S=0;fo(0,i,n+1) a[i]=_p[i]=_q[i]=0;}
bool ED;
signed main(){
    ll T;read(T);while(T--) solve(),cls();
    
    cerr << "Time: " << (double)clock()/CLOCKS_PER_SEC << "s\n";
    cerr << "Memory: " << abs(&ST - &ED) / 1024.0 / 1024.0 << " MB\n";
    return 0;
}