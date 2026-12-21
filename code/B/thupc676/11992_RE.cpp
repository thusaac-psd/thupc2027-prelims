#include<bits/stdc++.h>
#if defined(__i386__) || defined(__x86_64__)
#include<immintrin.h>
#endif
#define OTOMACHI_UNA_TEMPLATE_CPP
using namespace std;
using ll=long long;
using ull=unsigned long long;

namespace FastIO
{
// ------------------------------
#define IN_HAS_NEG
#define OUT_HAS_NEG
#define CHK_EOF
#define DISABLE_MMAP
// ------------------------------
#if __cplusplus < 201400
#error Please use C++14 or higher.
#endif
#if __cplusplus > 201700
#define INLINE_V inline
#else
#define INLINE_V
#endif
#if ( defined(LOCAL) || defined (_WIN32) ) && !defined(DISABLE_MMAP)
#define DISABLE_MMAP
#endif
#ifndef DISABLE_MMAP
#include<sys/mman.h>
#endif
#ifdef LOCAL
    inline char gc() { return getchar(); }
    inline void pc(char c) { putchar(c); }
#else
#ifdef DISABLE_MMAP
    INLINE_V constexpr int _READ_SIZE = 1 << 18;
    INLINE_V static char _read_buffer[_READ_SIZE], *_read_ptr = nullptr, *_read_ptr_end = nullptr;
    inline char gc()
    {
        if ( __builtin_expect(_read_ptr == _read_ptr_end, false) )
        {
            _read_ptr = _read_buffer;
            _read_ptr_end = _read_buffer + fread(_read_buffer, 1, _READ_SIZE, stdin);
#ifdef CHK_EOF
            if ( __builtin_expect(_read_ptr == _read_ptr_end, false) ) return EOF;
#endif
        }
        return *_read_ptr++;
    }
#else
    INLINE_V static const char *_read_ptr = (const char *)mmap(nullptr, INT_MAX, 1, 2, 0, 0);
    inline char gc() { return *_read_ptr++; }
#endif
    INLINE_V constexpr int _WRITE_SIZE = 1 << 18;
    INLINE_V static char _write_buffer[_WRITE_SIZE], *_write_ptr = _write_buffer;
    inline void pc(char c)
    {
        *_write_ptr++ = c;
        if ( __builtin_expect(_write_buffer + _WRITE_SIZE == _write_ptr, false) )
        {
            fwrite(_write_buffer, 1, _write_ptr - _write_buffer, stdout);
            _write_ptr = _write_buffer;
        }
    }
    INLINE_V struct _auto_flush
    {
        ~_auto_flush() { fwrite(_write_buffer, 1, _write_ptr - _write_buffer, stdout); }
    }	_auto_flush;
#endif
#ifdef CHK_EOF
    inline bool _isdigit(char c) { return ( c & 16 ) && c != EOF; }
    inline bool _isgraph(char c) { return c > 32 && c != EOF; }
#else
    inline bool _isdigit(char c) { return c & 16; }
    inline bool _isgraph(char c) { return c > 32; }
#endif
    template < class T >
    INLINE_V constexpr bool _is_integer = numeric_limits < T >::is_integer;
    template < class T >
    INLINE_V constexpr bool _is_signed = numeric_limits < T >::is_signed;
    template < class T >
    INLINE_V constexpr bool _is_unsigned = _is_integer < T > && !_is_signed < T >;
    template <> INLINE_V constexpr bool _is_integer < __int128 > = true;
    template <> INLINE_V constexpr bool _is_integer < __uint128_t > = true;
    template <> INLINE_V constexpr bool _is_signed < __int128 > = true;
    template <> INLINE_V constexpr bool _is_unsigned < __uint128_t > = true;
#undef INLINE_V
    inline void read(char &c) { do c = gc(); while ( !_isgraph(c) ); }
    inline void read_cstr(char *s)
    {
        char c = gc(); while ( !_isgraph(c) ) c = gc();
        while ( _isgraph(c) ) *s++ = c, c = gc();
        *s = 0;
    }
    inline void read(string &s)
    {
        char c = gc(); s.clear(); while ( !_isgraph(c) ) c = gc();
        while ( _isgraph(c) ) s.push_back(c), c = gc();
    }
#ifdef IN_HAS_NEG
    template < class T, enable_if_t < _is_signed < T >, int > = 0 >
    inline void read(T &x)
    {
        char c = gc(); bool f = true; x = 0;
        while ( !_isdigit(c) ) { if ( c == 45 ) f = false; c = gc(); }
        if ( f ) while ( _isdigit(c) ) x = x * 10 + ( c & 15 ), c = gc();
        else     while ( _isdigit(c) ) x = x * 10 - ( c & 15 ), c = gc();
    }
    template < class T, enable_if_t < _is_unsigned < T >, int > = 0 >
#else
    template < class T, enable_if_t < _is_integer < T >, int > = 0 >
#endif
    inline void read(T &x)
    {
        char c = gc(); while ( !_isdigit(c) ) c = gc();
        x = 0; while ( _isdigit(c) ) x = x * 10 + ( c & 15 ), c = gc();
    }
    inline void write(char c) { pc(c); }
    inline void write_cstr(const char *s) { while ( *s ) pc(*s++); }
    inline void write(const string &s) { for ( char c : s ) pc(c); }
#ifdef OUT_HAS_NEG
    template < class T, enable_if_t < _is_signed < T >, int > = 0 >
    inline void write(T x)
    {
        char buffer[numeric_limits < T >::digits10 + 1]; int digits = 0;
        if ( x >= 0 )  do buffer[digits++] =  ( x % 10 ) | 48, x /= 10; while ( x );
        else { pc(45); do buffer[digits++] = -( x % 10 ) | 48, x /= 10; while ( x ); }
        while ( digits ) pc(buffer[--digits]);
    }
    template < class T, enable_if_t < _is_unsigned < T >, int > = 0 >
#else
    template < class T, enable_if_t < _is_integer < T >, int > = 0 >
#endif
    inline void write(T x)
    {
        char buffer[numeric_limits < T >::digits10 + 1]; int digits = 0;
        do buffer[digits++] = ( x % 10 ) | 48, x /= 10; while ( x );
        while ( digits ) pc(buffer[--digits]);
    }
    template < int N > struct _tuple_io_helper
    {
        template < class ...T >
        static inline void _read(tuple < T... > &x)
        { _tuple_io_helper < N - 1 >::_read(x), read(get < N - 1 > (x)); }
        template < class ...T >
        static inline void _write(const tuple < T... > &x)
        { _tuple_io_helper < N - 1 >::_write(x), pc(32), write(get < N - 1 > (x)); }
    };
    template <> struct _tuple_io_helper < 1 >
    {
        template < class ...T >
        static inline void _read(tuple < T... > &x) { read(get < 0 > (x)); }
        template < class ...T >
        static inline void _write(const tuple < T... > &x) { write(get < 0 > (x)); }
    };
    template < class ...T >
    inline void read(tuple < T... > &x) { _tuple_io_helper < sizeof...(T) >::_read(x); }
    template < class ...T >
    inline void write(const tuple < T... > &x) { _tuple_io_helper < sizeof...(T) >::_write(x); }
    template < class T1, class T2 >
    inline void read(pair < T1, T2 > &x) { read(x.first), read(x.second); }
    template < class T1, class T2 >
    inline void write(const pair < T1, T2 > &x) { write(x.first), pc(32), write(x.second); }
    template < class T1, class ...T2 >
    inline void read(T1 &x, T2 &...y) { read(x), read(y...); }
    template < class ...T >
    inline void read_cstr(char *x, T *...y) { read_cstr(x), read_cstr(y...); }
    template < class T1, class ...T2 >
    inline void write(const T1 &x, const T2 &...y) { write(x), write(y...); }
    template < class ...T >
    inline void write_cstr(const char *x, const T *...y) { write_cstr(x), write_cstr(y...); }
    template < class T >
    inline void print(const T &x) { write(x); }
    inline void print_cstr(const char *x) { write_cstr(x); }
    template < class T1, class ...T2 >
    inline void print(const T1 &x, const T2 &...y) { print(x), pc(32), print(y...); }
    template < class ...T >
    inline void print_cstr(const char *x, const T *...y) { print_cstr(x), pc(32), print_cstr(y...); }
    inline void println() { pc(10); }
    inline void println_cstr() { pc(10); }
    template < class ...T >
    inline void println(const T &...x) { print(x...), pc(10); }
    template < class ...T >
    inline void println_cstr(const T *...x) { print_cstr(x...), pc(10); }
}
using namespace FastIO;

template<typename T>
inline constexpr T inf=T{};
template<>
inline constexpr int inf<int> = 1010000000;
template<>
inline constexpr ll inf<ll> = 2020000000000000000LL;

// 容器内的 128 位整数读入需配合 fast-io.cpp。
istream &operator>>(istream &,__int128 &);
istream &operator>>(istream &,__uint128_t &);

// 读入前先确定大小。两个声明使 array 和 vector 可以任意嵌套。
template<typename T,size_t N>
istream &operator>>(istream &,array<T,N> &);
template<typename T>
istream &operator>>(istream &,vector<T> &);

template<typename T,size_t N>
istream &operator>>(istream &in,array<T,N> &a){
	for(auto &x:a)
		if(!(in>>x)) break;
	return in;
}

template<typename T>
istream &operator>>(istream &in,vector<T> &a){
	if constexpr(is_same_v<T,bool>){
		for(auto bit:a){
			bool x;
			if(!(in>>x)) break;
			bit=x;
		}
	} else{
		for(auto &x:a)
			if(!(in>>x)) break;
	}
	return in;
}

// 容器预览最多展示 50 项。输出完整答案请逐项写出。
namespace preview{
constexpr size_t limit=50;

template<class T,class=void>
struct iterable:false_type{};

template<typename T>
struct iterable<T,void_t<decltype(begin(declval<const T &>())),decltype(end(declval<const T &>()))>>:true_type{};

template<typename T>
void value(ostream &out,const T &x);

// 只在打印时复制适配器，按实际出队顺序展示，保留原堆的比较器。
template<class Q,class Peek>
ostream &adapter(ostream &out,Q q,Peek peek){
	size_t n=q.size();
	out<<'[';
	for(size_t i=0;i<min(n,limit);++i){
		if(i) out<<',';
		value(out,peek(q));
		q.pop();
	}
	if(n>limit) out<<",...(total "<<n<<" elements)";
	return out<<']';
}
} // 命名空间 preview

template<class T,class C,class Compare>
ostream &operator<<(ostream &out,const priority_queue<T,C,Compare> &q){
	return preview::adapter(out,q,[](const auto &a) -> decltype(auto){return a.top();});
}

template<class T,class C>
ostream &operator<<(ostream &out,const queue<T,C> &q){
	return preview::adapter(out,q,[](const auto &a) -> decltype(auto){return a.front();});
}

template<class T,class C>
ostream &operator<<(ostream &out,const stack<T,C> &s){
	return preview::adapter(out,s,[](const auto &a) -> decltype(auto){return a.top();});
}

template<class Range>
ostream &print_preview(ostream &out,const Range &a){
	out<<'[';
	size_t i=0;
	for(const auto &x:a){
		if(i) out<<',';
		if(i++==preview::limit){
			out<<"...(total "<<distance(begin(a),end(a))<<" elements)";
			break;
		}
		preview::value(out,x);
	}
	return out<<']';
}

template<typename T,size_t N>
ostream &operator<<(ostream &out,const array<T,N> &a){
	return print_preview(out,a);
}

template<class T,class Alloc>
ostream &operator<<(ostream &out,const vector<T,Alloc> &a){
	return print_preview(out,a);
}

template<class T,class Alloc>
ostream &operator<<(ostream &out,const deque<T,Alloc> &a){
	return print_preview(out,a);
}

template<class A,class B>
ostream &operator<<(ostream &out,const pair<A,B> &p){
	out<<'(';
	preview::value(out,p.first);
	out<<',';
	preview::value(out,p.second);
	return out<<')';
}

template<class... Ts>
ostream &operator<<(ostream &out,const tuple<Ts...> &t){
	out<<'(';
	apply(
	    [&](const auto &...xs){
		    size_t i=0;
		    ((out<<(i++?",":""),preview::value(out,xs)),...);
	    },
	    t);
	return out<<')';
}

namespace preview{
template<typename T>
void value(ostream &out,const T &x){
	if constexpr(is_same_v<T,__int128>||is_same_v<T,__uint128_t>){
		__uint128_t u=x;
		if(x<0) out<<'-',u=0-u;
		char digits[40], *p=digits+40;
		do{
			*--p=char('0'+u%10);
			u/=10;
		} while(u);
		out.write(p,digits+40-p);
	} else if constexpr(iterable<T>::value&&!is_convertible_v<const T &,string_view>){
		print_preview(out,x);
	} else{
		out<<x;
	}
}

#if defined(DEBUG) || defined(LOCAL)
// 跳过函数实参和字符串内部的逗号，例如 debug(min(x,y), dq, pq)。
inline string_view next_name(string_view &names){
	int depth=0;
	char quote=0;
	size_t i=0;
	for(;i<names.size();++i){
		char c=names[i];
		if(quote){
			if(c=='\\')
				++i;
			else if(c==quote)
				quote=0;
		} else if(c=='\'')
			quote=c;
		else if(c=='('||c=='['||c=='{')
			++depth;
		else if(c==')'||c==']'||c=='}')
			--depth;
		else if(c=='<'&&i&&isalnum(static_cast<unsigned char>(names[i-1]))){
			// 跳过 pair<int,int>{...} 这类带模板参数的构造表达式。
			size_t j=names.find_first_of(">",i+1);
			if(j!=string_view::npos&&j+1<names.size()&&(names[j+1]=='{'||names[j+1]=='(')) i=j;
		} else if(c==','&&!depth)
			break;
	}
	auto name=names.substr(0,i);
	names.remove_prefix(min(i+1,names.size()));
	while(!names.empty()&&names.front()==' ') names.remove_prefix(1);
	return name;
}

template<class Label,class... Ts>
void log(int line,const Label &label,string_view names,const Ts &...xs){
	ostringstream out;
	out<<"(line "<<line<<"): ";
	if constexpr(!is_same_v<Label,nullptr_t>){
		out<<'<';
		label(out);
		out<<"> ";
	}
	size_t i=0;
	((out<<(i++?", ":"")<<next_name(names)<<'=',value(out,xs)),...);
	cerr<<out.str()<<'\n';
}
#endif
} // 命名空间 preview

// DEBUG 控制 cerr、debug 和 debugl。LOCAL 单独控制文件重定向。两者都可使用 dbg。
#ifdef DEBUG
#define debug(...) ::preview::log(__LINE__, nullptr, #__VA_ARGS__, ##__VA_ARGS__)
#define debugl(s, ...) ::preview::log(__LINE__, [&](auto &label_out_) { label_out_ << s; }, #__VA_ARGS__, ##__VA_ARGS__)
#else
#define cerr for(;false;) cerr
#define debug(...) ((void)0)
#define debugl(...) ((void)0)
#endif
#if defined(DEBUG) || defined(LOCAL)
#define dbg(...) ::preview::log(__LINE__, nullptr, #__VA_ARGS__, ##__VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

// 在闭区间 [l,r] 二分。无解返回 nullopt。用无符号差处理跨越整个有符号值域的情况。
template<class Int,class Pred>
optional<Int> first_true(Int l,Int r,Pred &&pred){
	static_assert(is_integral_v<Int>&&sizeof(Int)<=8);
	if(l>r||!pred(r)) return nullopt;
	while(l<r){
		Int mid=l+Int((ull(r)-ull(l))/2);
		if(pred(mid))
			r=mid;
		else
			l=mid+1;
	}
	return l;
}

template<class Int,class Pred>
optional<Int> last_true(Int l,Int r,Pred &&pred){
	static_assert(is_integral_v<Int>&&sizeof(Int)<=8);
	if(l>r||!pred(l)) return nullopt;
	while(l<r){
		Int mid=r-Int((ull(r)-ull(l))/2);
		if(pred(mid))
			l=mid;
		else
			r=mid-1;
	}
	return l;
}

// first_bit 和 last_bit 的参数必须非零。
inline int last_bit(ull x){
	assert(x);
	return 63-__builtin_clzll(x);
}

inline int first_bit(ull x){
	assert(x);
	return __builtin_ctzll(x);
}

inline int popc(ull x){return __builtin_popcountll(x);}

template<typename A,typename B>
inline bool chkmax(A &x,const B &y){
	if(x<y){
		x=y;
		return true;
	}
	return false;
}

template<typename A,typename B>
inline bool chkmin(A &x,const B &y){
	if(x>y){
		x=y;
		return true;
	}
	return false;
}

#ifndef OTOMACHI_STRING_ROLLING_HASH_CPP
#define OTOMACHI_STRING_ROLLING_HASH_CPP

////////////////////////////////////////////////////////////////
//
// https://github.com/ushg8877/Otomachi-Una-Library
// blob/main/string/rolling-hash.cpp
//
////////////////////////////////////////////////////////////////
const ll HM=(1LL<<61)-1;
const ll HB=[](){
	mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
	return uniform_int_distribution<ll>(256,HM-2)(rnd);
}();
vector<ll> hash_pw{1};

inline ll hash_fix(ll x){return x>=HM?x-HM:x;}

// 计算 (a*b+c) mod (2^61-1)，要求 0<=a,b,c<HM。
inline ll hash_mul(ll a,ll b,ll c=0){
	__uint128_t x=(__uint128_t)a*b+c;
	return hash_fix((ll)(x>>61)+(ll)(x&HM));
}

void init_hash(int n=0){
	assert(n>=0);
	if((size_t)n>=hash_pw.capacity()) hash_pw.reserve(max((size_t)n+1,2*hash_pw.size()));
	while(hash_pw.size()<=(size_t)n) hash_pw.push_back(hash_mul(hash_pw.back(),HB));
}

struct Hash{
	int l=0;
	ll h=0;

	ll v() const{return h;}

	friend bool operator==(const Hash &a,const Hash &b){return a.l==b.l&&a.h==b.h;}

	friend bool operator!=(const Hash &a,const Hash &b){return !(a==b);}
};

inline Hash operator+(const Hash &x,const Hash &y){
	assert(x.l>=0&&y.l>=0&&x.l<=INT_MAX-y.l);
	if(size_t(y.l)>=hash_pw.size()) init_hash(y.l);
	return {x.l+y.l,hash_mul(x.h,hash_pw[y.l],y.h)};
}

// 从 x 中去掉前缀 y。
inline Hash operator-(const Hash &x,const Hash &y){
	assert(0<=y.l&&y.l<=x.l);
	int n=x.l-y.l;
	if(size_t(n)>=hash_pw.size()) init_hash(n);
	return {n,hash_fix(x.h+HM-hash_mul(y.h,hash_pw[n]))};
}

template<typename T>
inline Hash operator+(const Hash &h,const T &x){
	assert(0<=h.l&&h.l<INT_MAX);
	ll v=x%HM;
	if(v<0) v+=HM;
	return {h.l+1,hash_mul(h.h,HB,v)};
}

template<typename T>
inline void operator+=(Hash &h,const T &x){
	h=h+x;
}

// 默认首位空格占位，off=0 直接传原串。返回按长度下标的前缀哈希，首项为空前缀。
vector<Hash> Hash_of(const string &s,int off=1){
	assert((off==0||(off==1&&!s.empty()&&s[0]==' '))&&s.size()<INT_MAX);
	int n=(int)s.size()-off;
	init_hash(n);
	vector<Hash> a(n+1);
	for(int i=1;i<=n;i++) a[i]=a[i-1]+(unsigned char)s[i-1+off];
	return a;
}

// 直接传原串，不加占位。闭区间 get(l,r) 使用 base 下标，空段返回单位元。
struct RollingHash{
	vector<Hash> prefix;
	int base;

	explicit RollingHash(string_view text="",int first=0):prefix(text.size()+1),base(first){
		assert(first==0||first==1);
		init_hash(int(text.size()));
		for(size_t i=0;i<text.size();++i) prefix[i+1]=prefix[i]+(unsigned char)text[i];
	}

	ull get(int l,int r) const{
		l-=base;
		r-=base;
		assert(l>=0&&r>=l-1&&r<int(prefix.size())-1);
		return (prefix[r+1]-prefix[l]).v();
	}
};

#endif

const int MAXN=1.5e5+5,MR=1.5e7+5+1.5e5;
bool Mbe;
int n;string s[MAXN];
bool vis1[MR],vis2[MR];
vector<int> pre[MAXN],suf[MAXN];
int nep[MR],idp[MR],lap[MR],nes[MR],las[MR],ids[MR];
bool vispre[MR],vissuf[MR];
RollingHash H[MAXN];
const int SZ = 1 << 21;
template < class U, class V, class H = hash < U > > class hash_table
{
	constexpr static int L = 20, N = 1 << L;
	int p[N], c; bitset < N > o; U u[N]; V v[N];
	inline int h(const U &x)const
	{
		static const unsigned long long d = chrono::system_clock::now().time_since_epoch().count();
		int i = x & ((1 << L) - 1);
		while ( o.test(i) && x != u[i] ) ++i &= N - 1; return i;
	}
public:
	inline int size()const { return c; }
	inline bool empty()const { return !c; }
	inline void clear() { if ( c < ( N >> 7 ) ) while ( c ) o.reset(p[--c]); else c = 0, o.reset(); }
	// inline bool count(const U &x)const { return o.test(h(x)); }
	inline V get(const U &x, const V &y = V{})const { int i = h(x); return o.test(i) ? v[i] : y; }
	inline V &operator[](const U &x)
	{
		int i = h(x); if ( o.test(i) ) return v[i];
		return o.set(i), p[c++] = i, u[i] = x, v[i] = V{};
	}
	inline V* count(const U &x)
	{
		int i = h(x); if ( o.test(i) ) return &v[i];
		return 0;
	}
};
hash_table<ull,int> mp;
bool Med;

int *pp[MAXN], *ss[MAXN];
int main(){
#ifdef LOCAL
	assert(freopen("Otomachi_Una.in","r",stdin));
	assert(freopen("Otomachi_Una.out","w",stdout));
#endif
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cerr<<"Memory: "<<(&Mbe-&Med)*1.0/1024/1024<<'\n';
	// cin>>n;
	read(n);
	for(int i=1;i<=n;i++) read(s[i]);
	sort(s+1,s+n+1,[&](const auto &x,const auto &y){return x.size()>y.size();});
	
	for(int i=1;i<=n;i++){
		int m=s[i].size();
		H[i]=RollingHash(s[i],1);
		pre[i].resize(m+1);
		suf[i].resize(m+1);
	}
	int m=0;
	for(int i=s[1].size();i>=1;i--){
		mp.clear();
		for(int j=1;j<=n;j++){
			if(s[j].size()<i) break;
			int m=s[j].size();
			pp[j]=&mp[H[j].get(1,i)];
		}
		for(int j=1;j<=n;j++){
			if(s[j].size()<i) break;
			int mx=s[j].size();
			ss[j]=mp.count(H[j].get(mx-i+1,mx));
			if (ss[j]&&!*ss[j]) *ss[j]=++m;
		}
		for(int j=1;j<=n;j++){
			if(s[j].size()<i) break;
			int k=s[j].size();
			pre[j][i]=*pp[j];
			if (ss[j]) suf[j][i]=*ss[j];
		}
	}
	cerr<<"here"<<endl;
	// assert(double(clock()) / CLOCKS_PER_SEC <= 2.5);
	// for(auto &[x,y]:mp) {
	// 	if(y==3) y=++m;
	// 	else y=0;
	// }
	int np=0,ns=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=s[i].size();j++){
			if(pre[i][j]){
				++np;
				nep[np]=lap[pre[i][j]];
				lap[pre[i][j]]=np;
				idp[np]=i;
			}
			if(suf[i][j]){
				++ns;
				nes[ns]=las[suf[i][j]];
				las[suf[i][j]]=ns;
				ids[ns]=i;
			}
		}
	}
	m=2;
	cerr<<"here"<<endl;
	assert(double(clock()) / CLOCKS_PER_SEC <= 3);
	vis1[1]=vis2[1]=1;
	for(int i=s[1].size();i>=1;i--){
		queue<int> q;
		for(int j=1;j<=n;j++){
			if(s[j].size()<i) break;
			if(vis1[j]&&!vispre[pre[j][i]]){
				vispre[pre[j][i]]=true;
				for(int tt=las[pre[j][i]],u=ids[tt];tt;tt=nes[tt],u=ids[tt])
					if(!vis1[u]){
					vis1[u]=true;m++;
					q.push(u);
				}
			}
		}
		while(!q.empty()){
			int u=q.front();q.pop();
			for(int j=s[u].size();j>=i;j--) if(pre[u][j]&&!vispre[pre[u][j]]){
				vispre[pre[u][j]]=true;
				for(int tt=las[pre[u][j]],v=ids[tt];tt;tt=nes[tt],v=ids[tt])
					if(!vis1[v]){
					vis1[v]=true;m++;
					q.push(v);
				}
			}
		}

		////////

		for(int j=1;j<=n;j++){
			if(s[j].size()<i) break;
			if(vis2[j]&&!vissuf[suf[j][i]]){
				vissuf[suf[j][i]]=true;
				for(int tt=lap[suf[j][i]],u=idp[tt];tt;tt=nep[tt],u=idp[tt])
					if(!vis2[u]){
					vis2[u]=true;m++;
					q.push(u);
				}
			}
		}
		while(!q.empty()){
			int u=q.front();q.pop();
			for(int j=s[u].size();j>=i;j--) if(suf[u][j]&&!vissuf[suf[u][j]]){
				vissuf[suf[u][j]]=true;
				for(int tt=lap[suf[u][j]],v=idp[tt];tt;tt=nep[tt],v=idp[tt])
					if(!vis2[v]){
					vis2[v]=true;m++;
					q.push(v);
				}
			}
		}
		if(m==2*n){cout<<i<<'\n';return 0;}
	}
	cout<<0<<'\n';
	return 0;
}

