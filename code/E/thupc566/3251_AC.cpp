// @Nullptr_qwq_ @Nullptr_qwQ_ @Nullptr_qWq_ @Nullptr_qWQ_ @Nullptr_Qwq_ @Nullptr_QwQ_ @Nullptr_QWq_ @Nullptr_QWQ_
// File uses UTF-8 encoding.
// Genshin@tzl_index545(UID:273152640)
// Ayaka bless me!
#include <bits/stdc++.h>
#include <cassert>
#define int long long
#define i64 long long
#define i32 signed
#define ui32 unsigned
#define ui64 unsigned long long
#define i128 __int128_t
#define ui128 __uint128_t
#define rep(i,x,y,z) for(int i=(x),i##misaka=(y);i<=i##misaka;i+=(z))
#define per(i,x,y,z) for(int i=(x),i##mik0t0=(y);i>=i##mik0t0;i-=(z))
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define _1 first
#define _2 second
#define ld long double
#define cint const int
#define pcnt __builtin_popcountll
#define vint vector<int>
#define vpii vector<pair<int,int> >
using namespace std;

constexpr int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);
constexpr int mod=998244353;
constexpr long double EPS=1e-7;
constexpr int maxn=1.2e5;
int gcd(int a,int b){
    if(!a || !b)	return a+b;
    unsigned az=__builtin_ctzll(a),bz=__builtin_ctzll(b);unsigned z=min(az,bz);b>>=bz;
    while(a){	a>>=az;int d=a-b;az=__builtin_ctzll(d),b=min(a,b),a=(d<0?-d:d);}
    return b<<z;
}
template<typename T>void chkmin(T& x,const T& y){return y<x?(x=y,void()):void();}
template<typename T>void chkmax(T& x,const T& y){return x<y?(x=y,void()):void();}
bool Mbe;
inline void inc(int &x,int y){	x=(x+y>=mod?x+y-mod:x+y);}
inline void dec(int &x,int y){	x=(x-y<0?x-y+mod:x-y);}

int fac[maxn],finv[maxn];
i64 fpow(i64 x,int y){
    i64 rt=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) rt=1ll*rt*x%mod;
    return rt;
}int inv(int x){	return fpow(x,mod-2);}
void init(int n){
    fac[0]=fac[1]=1;finv[0]=finv[1]=1;
    rep(i,2,n,1){	fac[i]=1ll*fac[i-1]*i%mod;}finv[n]=inv(fac[n]);
    per(i,n-1,1,1){	finv[i]=1ll*finv[i+1]*(i+1)%mod;}
}inline int C(int n,int m){    return (n<m || m<0?0:1ll*fac[n]*finv[m]%mod*finv[n-m]%mod);}

#ifdef ONLINE_JUDGE
constexpr bool IS_DEBUG=0;
#else
constexpr bool IS_DEBUG=1;
#endif 
template<class T> void debug_out(const T&x){if(IS_DEBUG){cerr<<x;}}
template<class T1,class T2> void debug_out(const pair<T1,T2> &x){if(IS_DEBUG){cerr<<"(";debug_out(x._1);cerr<<",";debug_out(x._2);cerr<<")";}}
template<class T> void debug_out(const vector<T> &x){if(IS_DEBUG){cerr<<"{";if(!x.empty()){rep(i,0,(int)x.size()-2,1) debug_out(x[i]),cerr<<",";debug_out(x.back());}cerr<<"}";}}
void debug(){	if(IS_DEBUG) cerr<<endl;}
template <class T,class... types>void debug(const T val,const types... args){	if(IS_DEBUG){ debug_out(val);cerr<<" ";debug(args...);}}


//Think at :
//Code at :

bool Med;
signed main()
{ios::sync_with_stdio(0);cin.tie(0);cerr<<fixed<<setprecision(3)<<(&Mbe-&Med)/1048576.0<<"MiB"<<endl;
    int n;cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    rep(i,1,m,1){
        cout<<i<<" "<<i+m-1<<endl;
    }
    string r;cin>>r;r=" "+r;
    rep(i,1,m-1,1)    if(r[i]=='1' && r[i+1]=='0'){
        cout<<i<<endl;return 0;
    }
    rep(i,1,m,1)    if(r[i]=='1'){
        cout<<i+m-1<<endl;return 0;
    }
    cout<<2*m<<endl;return 0;
    return 0;
}
