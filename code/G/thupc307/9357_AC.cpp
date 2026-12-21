#pragma GCC optimize("Ofast,inline,unroll-loops")
#ifdef GTRAKIOI
#define _GLIBCXX_DEBUG //交题前记得注释掉不然容易T。
#endif
#include<bits/stdc++.h>
#include<cassert>
// #include<stdio.h>
#define File(s) freopen(#s".in","r",stdin),freopen(#s".out","w",stdout)
#ifdef GTRAKIOI
#include"tpl/deb_20.cpp"
#define defrog(...) fprintf(stderr,__VA_ARGS__)
#define deb(x) (std::cerr<<#x<<"@"<<__LINE__<<"="<<(x)<<'\n')
#else
#define defrog(...) 1
#define deb(x) 1
#define debug(...) 1
#define debugArr(...) 1
#endif
#define defrogf(...) defrog(__VA_ARGS__)
#define Tp template<typename T>
#define Tl template<typename T
#define Tr >
#define IS(cond) ,std::enable_if_t<(cond), int> = 0
#if __cplusplus>=201703L
#define register
#endif

#ifdef _MSC_VER
#if __has_include(<__msvc_int128.hpp>)
#include <__msvc_int128.hpp> // https://stackoverflow.com/a/76440171
#define __int128 std::_Signed128
#define __int128_t std::_Signed128
#define __uint128_t std::_Unsigned128
#define __SIZEOF_INT128__ 16
#endif
#endif
using ll=long long;
// #define int ll
using ull=unsigned long long;
#ifdef __SIZEOF_INT128__
using lll=__int128;
// using ulll=unsigned __int128;
#endif
using db=double;
using ld=long double;
#define INT_ALIAS(w) using i##w=std::int##w##_t;using u##w=std::uint##w##_t;
INT_ALIAS(8) INT_ALIAS(16) INT_ALIAS(32) INT_ALIAS(64)
#ifdef __SIZEOF_INT128__
using i128=__int128_t;
using u128=__uint128_t;
using i7=__int128_t;
using u7=__uint128_t;
template <class T>
using to_unsigned = typename std::conditional<
    std::is_same<T, __int128_t>::value ||
        std::is_same<T, __int128>::value,
    std::common_type<__uint128_t>,
    typename std::conditional<std::is_signed<T>::value,
                              std::make_unsigned<T>,
                              std::common_type<T>>::type>::type;
#else
template <class T>
using to_unsigned = std::make_unsigned<T>;
#endif
template <class T> using to_unsigned_t = typename to_unsigned<T>::type;

template<typename T>using vv=std::vector<T>;
template<typename T>using V=std::vector<T>;
using pii=std::pair<int,int>;
using vi=V<int>;
using vll=V<ll>;
using vpii=V<pii>;
using vvi=V<vi>;
template<typename T>using pq=std::priority_queue<T>;
template<typename T>using pqg=std::priority_queue<T,std::vector<T>,std::greater<>>;
#define pb push_back
#define eb emplace_back
#define pob pop_back
#define all(cont) std::begin(cont),std::end(cont)
#define rall(cont) std::rbegin(cont),std::rend(cont)

#define G90 1
#ifdef G90
char ibuf[1<<15],*p1,*p2;
#define getchar() (p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,1<<15,stdin),p1==p2)?EOF:*p1++)
#endif
struct FastIO{
	Tl IS(!std::numeric_limits<T>::is_signed) Tr inline void oint(T x){
		T y=1;
		while(y<=x/10)y*=10;
		do putchar(int(x/y)|48),x%=y,y/=10;while(y);
	}
	Tl IS(std::numeric_limits<T>::is_signed) Tr inline void oint(const T&x){
		if(x<0){
			putchar('-');
			oint<to_unsigned_t<T>>(-x);
		}else oint<to_unsigned_t<T>>(x);
	}
	#ifdef G90
	Tl=int IS(std::numeric_limits<T>::is_integer) Tr inline T rint(){register char c,f=0;while((c=getchar())<48||c>57)f|=c=='-';to_unsigned_t<T> a=c&15;while((c=getchar())>=48&&c<=57)a=a*10+(c&15);return f?~a+1:a;}
	// inline ll rll(){rg char c,f=0;while((c=getchar())<48||c>57)f|=c=='-';rg ull a=c&15;while((c=getchar())>=48&&c<=57)a=a*10+(c&15);return f?~a+1:a;}
//	inline operator int(){return rint();}
	// inline operator ll(){return rll();}
	Tl IS(std::numeric_limits<T>::is_integer) Tr inline operator T(){return rint<T>();}
	inline char rchar(){register char c;while(!isgraph(c=getchar()));return c;}
	inline int rstr(char*s){register char c;while(!isgraph(c=getchar()));int cnt=-1;do s[++cnt]=c;while(isgraph(c=getchar()));s[++cnt]=0;return cnt;}
	inline std::string rs(){register char c;while(!isgraph(c=getchar()));std::string s;do s+=c;while(isgraph(c=getchar()));return s;}
	#else
	Tp requires requires(std::istream&is,T&x){is>>x;} inline operator T(){T a;std::cin>>a;return a;}
	inline char rchar(){return char(*this);}
	inline int rstr(char*s){register char c=-1;while(!isgraph(c=char(std::cin.get())));int cnt=-1;do s[++cnt]=c;while(isgraph(c=char(std::cin.get())));s[++cnt]=0;return cnt;}
	inline std::string rs(){return *this;}
	#endif
	Tl IS(std::numeric_limits<T>::is_integer) Tr inline void print(const T&x){oint(x);}
	inline void print(const char&x){putchar(x);}
	inline void print(const char*const&x){for(int i=0;x[i];++i)putchar(x[i]);}
	#if __cplusplus >= 202002L
	Tp requires std::ranges::range<T> inline void print(const T&c){
		bool first=true;
		for(const auto&x:c){
			if(!first)putchar(' ');
			first=false;
			print(x);
		}
	}
	#endif
	inline void print(const std::string&x){for(int i=0;x[i];++i)putchar(x[i]);}

	// print with separators
	// inline void prints(){putchar('\n');}
	// inline void prints(const auto&x,const auto&...rst){print(x),putchar(' '),prints(rst...);}
	inline void prints(const auto&...x){((print(x),putchar(' ')),...);putchar('\n');}
}g90;
inline void YON(const bool&x){puts(x?"YES":"NO");}
inline void Yon(const bool&x){puts(x?"Yes":"No");}
inline void yon(const bool&x){puts(x?"yes":"no");}

template<typename T=int>std::vector<T>rvec(std::size_t n,std::size_t start=0) {
	std::vector<T>res(start+n);
	for(std::size_t i=start;i<start+n;++i)res[i]=g90;
	return res;
}

std::mt19937_64 rng(u32(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
Tl IS(std::is_floating_point<T>::value) Tr inline T rnd(const T&a,const T&b){
	return std::uniform_real_distribution<T>(a,b)(rng);
}
Tl IS(std::numeric_limits<T>::is_integer) Tr inline T rnd(const T&a,const T&b){
	return std::uniform_int_distribution<T>(a,b)(rng);
}
namespace MY_STD{
	Tp inline T abs(const T&a){return a<0?-a:a;}
}
#if __cplusplus >= 202002L
namespace all{
	using namespace std::ranges;
	using namespace std::views;

	//ambiguous ones
	using std::views::iota;
	using std::views::empty;
	using std::views::reverse;
	inline constexpr auto&R=std::views::reverse;
}
#else
#define ssize(a) int((a).size())
#endif
struct DSU{//unweighted
	using key_type=int;

	std::vector<key_type>fa,size;
	inline DSU(key_type n):fa(n),size(n,1){std::iota(fa.begin(),fa.end(),0);}
	inline key_type& getFa(key_type x){
		while(x^fa[x])x=fa[x]=fa[fa[x]];
		return fa[x];
	}
	inline key_type& operator[](const key_type&x){return getFa(x);}
	inline auto canMerge(const key_type&u,const key_type&v){return getFa(u)!=getFa(v);}
	inline bool merge(key_type u,key_type v){
		u=getFa(u),v=getFa(v);
		return (u)!=(v)&&(size[u]<size[v]&&(std::swap(u,v),1),fa[v]=u,size[u]+=size[v],size[v]=0,true);
	}

};

template<typename Compare=std::less<>>inline bool ckmax(auto& a,const auto& b,const Compare&comp={}){return comp(a,b)?(a=b,true):false;}
template<typename Compare=std::less<>>inline bool ckmin(auto& a,const auto& b,const Compare&comp={}){return comp(b,a)?(a=b,true):false;}

inline auto divf(const auto&a,const auto&b){
	return a / b - ((a ^ b) < 0 && a % b);
}
inline auto divc(const auto&a,const auto&b){
	return -divf(-a, b);
}

#define fi first
#define se second
// #define x first
// #define y second

constexpr int N=-2026,M=1000000007;
struct mint{
	int x;
	constexpr mint(int x=0):x((x%M+M)%M){}
	mint(ll x):x((x%M+M)%M){}
	explicit operator int()const{return x;}
	auto&operator+=(const mint&_){x+=_.x;if(x>=M)x-=M;return*this;}
	auto&operator-=(const mint&_){x+=M-_.x;if(x>=M)x-=M;return*this;}
	constexpr auto&operator*=(const mint&_){x=x*(ll)_.x%M;return*this;}
	constexpr mint pow(ll b=M-2)const{mint res=1,a=*this;for(;b;a*=a,b>>=1)if(b&1)res*=a;return res;}
	constexpr mint inv()const{return pow();}
	auto&operator/=(const mint&_){return *this*=_.pow();}
	#define GEN(op) friend auto operator op(mint a,const mint&b){return a op##= b;}
	GEN(+) GEN(-) GEN(*) GEN(/)
	#undef GEN
	friend auto&operator>>(std::istream&i,mint&a){ll x;i>>x;a=x;return i;}
	friend auto&operator<<(std::ostream&o,mint a){return o<<a.x;}
};
/*namespace atcoder{
	// template<int m>auto&operator<<(auto&o,atcoder::static_modint<m> x){
		// return o<<x.val();
	// }
	auto&operator<<(auto&o,mint x){
		return o<<x.val();
	}
}*/

inline int qpow(ll a,auto b){int res=1;for(;b;a=a*a%M,b>>=1)if(b&1)res=res*a%M;return res;}
// #define pow qpow
signed main(){
	using std::cin,std::cout,std::cerr;
	//std::ios::sync_with_stdio(0);std::cin.tie(0);std::cout.tie(0);
	int n=g90,m=g90;
	V<std::array<int,3>>edges(m);
	vvi e(n+1),eT(n+1);
	for(auto&[w,u,v]:edges){
		// int u,v,w;
		u=g90,v=g90,w=g90;
		e[u].eb(v);
		eT[v].eb(u);
	}
	sort(all(edges));
	int s=g90,l=g90;
	vi q=rvec(l);
	vi isq(n+1);
	for(auto&x:q)isq[x]=1,assert(x!=s);
	ll ans=0;
	// vi pas(n+1);
	// std::set<pii>rble;
	// vi rble(n+1);
	vi dfn(n+1),low(n+1),bel(n+1);
	int tms=0,scnt=0;
	vi stk;
	auto dfs=[&](auto&&self,int u)->void {
		low[u]=dfn[u]=++tms;
		stk.eb(u);
		for(int v:e[u])if(!dfn[v]){
			self(self,v);
			ckmin(low[u],low[v]);
		}else if(!bel[v]){
			ckmin(low[u],dfn[v]);
		}
		if(dfn[u]==low[u]){
			++scnt;
			do{
				int x=stk.back();
				stk.pop_back();
				bel[x]=scnt;
				if(x==u)break;
			}while(1);
		}
	};
	for(int i=1;i<=n;++i)if(!dfn[i])dfs(dfs,i);
	vvi G(scnt+1);vi srble(scnt+1),sisq(scnt+1);
	for(int i=1;i<=n;++i){
		sisq[bel[i]]|=isq[i];
		for(int j:e[i])if(bel[j]!=bel[i])G[bel[i]].eb(bel[j]);
	}
	{
		auto&e=G;
		debug(e,sisq);
		vi vis(scnt+1);
		auto df4=[&](auto&&self,int u)->bool {
			int&flag=srble[u]|=sisq[u];
			if(vis[u]++)return flag;
			for(int v:e[u]){
				flag|=self(self,v);
			}
			return flag;
		};
		df4(df4,bel[s]);
		// for(int i=1;i<=scnt;++i)df4(df4,i);
	}
	vi rdeg(n+1);
	debug(e,eT);
	for(int i=1;i<=n;++i)rdeg[i]=ssize(e[i])+ssize(eT[i]);
	for(int u=1;u<=n;++u){
		for(int v:e[u])if(!(srble[bel[u]]&&srble[bel[v]])){
			--rdeg[u],--rdeg[v];
		}
	}
	debug(rdeg,srble,bel);
	reverse(all(edges));
	DSU ufs(n+1);
	for(auto&x:q)ufs.merge(x,q[0]);
	for(auto&[w,x,y]:edges)if(srble[bel[x]]&&srble[bel[y]]){
		
		if(ufs.canMerge(x,y)){
			ufs.merge(x,y);
		}else ans+=w;
	}
	// std::set<pii>inans;
	// auto add=[&](auto&&self,int u,int v,int w=0)->void{//srble[bel[x]]&&srble[bel[y]]&&
		// if(!(srble[bel[u]]&&srble[bel[v]]))return;
		// debug(u,v,w);
		// if(inans.count({u,v}))return;
		// ans+=w;
		// inans.emplace(u,v);
		// for(int x:{u,v}){
			// rdeg[x]--;
			// if(!isq[x]&&rdeg[x]==1){
				// for(int y:e[x])if(!inans.count({x,y})){
					// self(self,x,y,0);
				// }
				// for(int y:eT[x])if(!inans.count({y,x})){
					// self(self,y,x,0);
				// }
			// }
		// }
	// };
// 	
	// {
		// auto&self=add;
		// int x=s;
		// if(!isq[x]&&rdeg[x]==1){
			// for(int y:e[x])if(!inans.count({x,y})){
				// self(self,x,y,0);
			// }
			// for(int y:eT[x])if(!inans.count({y,x})){
				// self(self,y,x,0);
			// }
		// }
	// }
	// for(int x=1;x<=n;++x){
		// auto&self=add;
		// if(!isq[x]&&rdeg[x]==1){
			// assert(0);
		// }
	// }
	// for(auto&[w,x,y]:edges){
		// add(add,x,y,w);
	// }
	cout<<ans;
}//main()
