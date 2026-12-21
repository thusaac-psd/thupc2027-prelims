//Ver 26/11/7
//Code by __yun__ 
#define Online
#include<bits/stdc++.h>
#define int long long
using namespace std;
#define pb emplace_back
#define ep emplace
#define mkp make_pair
#define fi first
#define se second
#define chmax(x,y) (x=max(x,y))
#define chmin(x,y) (x=min(x,y))
#define all(x) x.begin(),x.end()
#define lowbit(x) ((x)&(-x))
#define squ(x) ((x)*(x))
#define msqu(x) (((ll)(x)*(x))%mod)
#define il inline
#define PTL cerr<<"==============================\n"
#define endl '\n'
#define cout cerr
#define vi vector<int>
#define vpii vector<pii>
#define i128 __int128
typedef long long ll;
typedef double db;
typedef unsigned long long ull;
using pii=pair<int,int>;
using pli=pair<ll,int>;
using pll=pair<ll,ll>;
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
#ifndef _YUN_MOD_
#define _YUN_MOD_
constexpr int mod=998244353;
//constexpr int mod=1e9+7;
//int mod;
//constexpr int inv2=(mod+1)/2,inv3=(mod+1)/3,I=86583718;
inline int poww(int x,int y){
	int res=1;while(y){if(y&1)res=(ll)res*x%mod;;y>>=1,x=(ll)x*x%mod;}
	return res;
}
inline int poww(int x,int y,int m){
	int res=1;while(y){if(y&1)res=(__int128)res*x%m;;y>>=1,x=(__int128)x*x%m;}
	return res;
}
namespace Modulo{
	inline int& Add(int &x,int y){return (x+=y)>=mod&&(x-=mod),x;}
	inline int add(int x,int y){return Add(x,y);}
	inline int& Sub(int &x,int y){return (x-=y)<0&&(x+=mod),x;}
	inline int sub(int x,int y){return Sub(x,y);}
	inline int& InEx(int &x,bool op,int y){return op?Add(x,y):Sub(x,y);}
}
namespace Permutation_and_Combination{
	vi fac,invf,inv;
	il int getinv(int x){return poww(x,mod-2);}
	il void Getfac(int n){
		fac.resize(n+3);
		fac[0]=1;for(int i=1;i<=n;i++)fac[i]=(ll)fac[i-1]*i%mod;
	}
	il void Getinv(int n){
		Getfac(n);invf.resize(n+3);invf[n]=getinv(fac[n]);
		for(int i=n-1;i>=0;i--)invf[i]=(ll)invf[i+1]*(i+1)%mod;
	}
	il void Getinvn(int n){
		inv.resize(n+3);inv[1]=1;
		for(int i=2;i<=n;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
	}
	il int A(int n,int m){return (n>=m&&m>=0)?((ll)fac[n]*invf[n-m]%mod):0;}
	il int C(int n,int m){return (n>=m&&m>=0)?((ll)fac[n]*invf[m]%mod*invf[n-m]%mod):0;}
}
#endif
using namespace Modulo;
//using namespace Permutation_and_Combination;
ll max(ll x,signed y){return max(x,(ll)y);}
ll min(ll x,signed y){return min(x,(ll)y);}
constexpr int inf=0x3f3f3f3f;
constexpr ll Inf=0x3f3f3f3f3f3f3f3f;
namespace Fast_IO {
	#ifdef Online
	constexpr signed maxn=1<<20;char buf[maxn],obuf[maxn],*_p1=buf,*_p2=buf,*_p3=obuf;
    #define gc() (_p1==_p2&&(_p2=(_p1=buf)+fread(buf,1,maxn,stdin),_p1==_p2)?EOF:*_p1++)
    #define flush() (fwrite(obuf,1,_p3-obuf,stdout))
    #define pc(x) (_p3==obuf+maxn&&(flush(),_p3=obuf),*_p3++=(x))
    class Flush{public:~Flush(){flush();}}sto_orz;
	#elif defined(__unix__)
	#define gc() getchar_unlocked()
	#define pc(x) putchar_unlocked(x)
	#else
	#define gc() _getchar_nolock()
	#define pc(x) _putchar_nolock(x)
	#endif
	template<typename T> il T& read(T &s){
		s=0;bool f=0;signed c=gc();while(!isdigit(c))f^=(c=='-'),c=gc();
		while(isdigit(c)){s=(s<<3)+(s<<1)+(c^48),c=gc();}f&&(s=-s,1);return s;
	}
	il int& mod_rd(int &s){
		s=0;char c=gc();while(!isdigit(c))c=gc();
		while(isdigit(c)){s=((ll)s*10%mod+(c^48))%mod;c=gc();}return s;
	}
	template<typename T> il void write(T x){
		static signed St[40],Top=0;using U=typename make_unsigned<T>::type;U y;
		if constexpr (is_signed<T>::value){if(x<0)pc('-'),y=U(0)-static_cast<U>(x);else y=static_cast<U>(x);}
		else y=x;;do{St[++Top]=y%10,y/=10;}while(y);while(Top)pc(St[Top--]^48);
	}
	il void write(i128 x){
		static signed St[40],Top=0;if(x<0)pc('-'),x=-x;
		do{St[++Top]=x%10,x/=10;}while(x);while(Top)pc(St[Top--]^48);
	}
	il void bwrite(int x,signed n=-1){
		stack<bool> st;do st.push(x&1),x>>=1;while(x);
		if(~n)for(signed i=1;i<=n-(signed)st.size();i++)cout<<'0';
		while(!st.empty())cout<<(st.top()),st.pop();
	}
	il char& read(char &c){do c=gc();while(isspace(c));return c;} il void write(char c){pc(c);}
	template<typename T>il void read(basic_string<T> &s){T c;read(c),s.clear();do s+=c;while(!isspace(c=gc())&&~c);}
	template<typename T>il void write(const basic_string<T> &s){for(T c:s)write(c);}
	template<typename T>il void write(const vector<T> &s){for(T x:s)write(x),pc(' ');}
	il void read(char *x){char c;read(c);do *(x++)=c;while(!isspace(c=gc())&&~c);}
	il void write(char *x){while(*x)pc(*(x++));} il void write(const char *x){while(*x)pc(*(x++));}
	template<typename T1,typename T2>il void read(pair<T1,T2> &x){read(x.fi),read(x.se);}
	template<typename T1,typename T2>il void write(pair<T1,T2> x){write(x.fi),pc(' '),write(x.se);}
	template<typename T>il void read(T *a,signed len){for(signed i=0;i<len;i++)read(*(a+i));}
	template<typename T>il void write(T *a,signed len){for(signed i=0;i<len;i++)write(*(a+i)),pc(' ');pc('\n');}
	template<class T> il T read(){T s;read(s);return s;}il void write(bool x){pc(x?'1':'0');}
	template<typename type,typename...T>il void read(type &x,T&...y){read(x),read(y...);}
    template<typename type,typename...T>il void write(const type &x,const T&...y){write(x),write(y...);}
	#define Endl write('\n')
	#define Space write(' ')
	#undef gc
	#undef pc
	#ifdef Online
	#undef flush
	#endif
}
using namespace Fast_IO;
struct DSU{
	vi p;
	DSU(int n):p(n+1,-1){}
	int find(int x){return p[x]<0?x:p[x]=find(p[x]);}
	il void maintain(int x,int y){if(p[x]<p[y])swap(x,y);p[y]+=p[x];p[x]=y;}
	il bool merge(int x,int y){return ((x=find(x))^(y=find(y)))&&(maintain(x,y),1);}
	il bool connected(int x,int y){return !(find(x)^find(y));}
	il void assign(int n){vector<int>(n+1,-1).swap(p);}	
};
struct BIT{
	vi val;int n;
	BIT(int _n,int _v=0):n(_n){val.assign(n+1,_v);}
	~BIT(){vi().swap(val);}
	void update(int x,int _v){for(;x<=n;x+=lowbit(x))val[x]+=_v;}
	int query(int x){int res=0;for(;x;x-=lowbit(x))res+=val[x];;return res;}
	int query(int l,int r){return l<=r?query(r)-query(l-1):0;}
};
struct Point{
	int x,y;
	Point(int _0=0,int _1=0):x(_0),y(_1){}
	Point operator + (const Point &o)const{return Point(x+o.x,y+o.y);}
	Point operator - (const Point &o)const{return Point(x-o.x,y-o.y);}
	Point operator / (const Point &o)const{return Point(x/o.x,y/o.y);}
	int operator * (const Point &o)const{return x*o.x+y*o.y;}
	i128 operator ^ (const Point &o)const{return (i128)x*o.y-(i128)y*o.x;}
	bool operator == (const Point &o)const{return x==o.x&&y==o.y;}
	void read(){::read(x,y);}
	void print(string lable="")const{write(lable,'(',x,',',y,')');}
};
Point a[4],b[4],u,v,w,A,B;
bool check(const Point &x,const Point &y,const Point &z){
	Point p=u-x;
	if(!(p==v-y)||!(p==w-z))return 0;
	i128 cab=A^B,ccb=p^B,cca=p^A;
	if(ccb%cab||cca%cab)return 0;
	i128 d=ccb/cab;
	if(d%3)return 0;
	return 1;
}
il void solve(){
//	write("=========\n");
	Point x,y,z;
	x.read(),y.read(),z.read(),u.read(),v.read(),w.read();
	Point xy=y-x;
	a[0]=x,a[1]=y;a[2]=y+xy;a[3]=a[2]+xy;
	b[0]=z;for(int i=1;i<4;i++)b[i]=b[i-1]+xy;
	A=xy,B=b[1]-a[0];
//	for(int i=0;i<4;i++)a[i].print("A"+to_string(i)),Space;;Endl;
//	for(int i=0;i<4;i++)b[i].print("B"+to_string(i)),Space;;Endl;
	write(check(a[0],a[1],b[0])||
		  check(b[1],a[1],a[2])||
		  check(a[3],b[2],a[2])||
		  check(b[1],a[1],b[0])||
		  check(b[1],b[2],a[2])||
		  check(a[3],b[2],b[3])?"Yes":"No"
	),Endl;
}
signed main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
//	ios::sync_with_stdio(false);
//	cin.tie(0);cout.tie(0);
	int _T=1;//cin>>_T;
	read(_T);
	while(_T--){
		solve();
	}
    return 0;
}