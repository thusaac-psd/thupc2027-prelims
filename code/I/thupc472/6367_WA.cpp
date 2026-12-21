#include<bits/stdc++.h>
using namespace std;
namespace zhr{
#define AC 0
#define Debug 1
#define D(...) print(#__VA_ARGS__, __VA_ARGS__)
	template<typename... Args>
	void print(const char* names, Args&&... args){if(!Debug) return;auto print_one = [&](const char*& p, auto&& v, bool is_first) {if (!is_first) std::cerr << ", ";while (*p == ' ') p++;while (*p && *p != ',') std::cerr << *p++;std::cerr << ": " << v;if (*p == ',') p++;};bool first = true;((print_one(names, forward<Args>(args), first), first = false), ...);cerr << '\n';}
#define tab cout << "    "
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define uint unsigned int
#define vi vector<int>
#define vp vector<pair<int, int> >
#define ar(x) array<int, x>
#define _all(x) x.begin(), x.end()
#define _sz(x) ((int)(x.size()))
#define db double
#define fst first
#define scd second
#define mkp make_pair
#define pii pair<int,int>
#define inl inline
#define TTr int T;T=read();while(T--)
#define TTc int T;cin>>T;while(T--)
#define up(l,r,i) for(int i=(l);i<=(r);++i)
#define dn(r,l,i) for(int i=(r);i>=(l);--i)
#define upp(l,r,i,k) for(int i=(l);i<=(r);i+=(k))
#define dnn(r,l,i,k) for(int i=(r);i>=(l);i-=(k))
#define mems(a, x) memset((a), (x), sizeof(a))
#define Open(s) freopen(s".in","r",stdin);freopen(s".out","w",stdout);
#define ctz __builtin_ctz
#define ppc __builtin_popcount
#define ctzll __builtin_ctzll
#define ppcll __builtin_popcountll
#define ctn continue
#define brk break
#define see cerr<<"Running on line "<<__LINE__<<endl;
	const int inf = 0x3f3f3f3f;
	const ll infll = 0x3f3f3f3f3f3f3f3f;
	const double eps = 1e-8;
	template <class T> constexpr inline T abs(T a){return a < 0 ? -a : a;}
	template <class T> constexpr inline void ckmin(T &a, T b){a = a < b ? a : b;}
	template <class T> constexpr inline void ckmax(T &a, T b){a = a > b ? a : b;}
	template <class T> constexpr inline T gcd(T a, T b) {if(!a || !b) return a | b;T az = ctzll(a), bz = ctzll(b), z = min(az, bz);for (b >>= bz; a; ) {a >>= az; T d = a - b;az = ctzll(a - b), b = min(a, b), a = (d < 0) ? -d : d;} return b << z;}
	template <class T> constexpr inline T lcm(T a, T b){return a / gcd(a, b) * b;}
	inline int ksm(int a, int m){int ans = 1;while(m) {if (m & 1) ans *= a;a *= a;m >>= 1;}return ans;}
	inline int ksm(int a, int m, int p){int ans = 1;while(m) { if(m & 1) ans = 1ll * ans * a % p;a = 1ll * a * a % p;m >>= 1;}return ans;}
	inline void fast_sort(vi &a){if (_sz(a) <= 300) return sort(_all(a));const int B = 8, d = 4, msk = (1 << B) - 1;static int cnt[1 << B];vi tmp(_sz(a));for(int i = 0; i < d * B; i += B){mems(cnt, 0);for(int j = 0; j < _sz(a); j++) cnt[a[j] >> i & msk]++;for(int j = 1; j < 1 << B; j++) cnt[j] += cnt[j - 1];for(int j = _sz(a) - 1; j >= 0; j--) tmp[--cnt[a[j] >> i & msk]] = a[j];swap(a, tmp);}}
	inline bool Isprime(int x){if(x <= 1) return false;for(int i = 2; i * i <= x; i = -~i) if(x % i == 0) return false;return true;}
	inline int lowbit(int x){return x & -x;}
	mt19937_64 rng(time(0));
	inline ll Rand(ll l, ll r){return rng() % (r - l + 1) + l;}
	inline long long power(long long a, long long b, long long p) {long long res = 1; for (a %= p; b; b >>= 1) {if (b & 1) res = (__int128) res * a % p;a = (__int128) a * a % p;} return res;}
	const long long BASE[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
	inline bool miller_rabin(long long n) {if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;long long s = __builtin_ctzll(n - 1), d = n >> s;for (long long a : BASE) {long long p = power(a, d, n), i = s;while (p != 1 && p != n - 1 && a % n && i--) p = (__int128) p * p % n;if (p != n - 1 && i != s) return false;} return true;}
	inline int TIME(){return chrono::duration_cast<chrono::milliseconds>(chrono::system_clock::now().time_since_epoch()).count();}
	constexpr int __mint_global_mod = 998244353;
#define mod __mint_global_mod
	struct mint {
		int val;
		explicit operator int() const {return val;}
		static int norm(int x) {return x<0?x+mod:x;}
		mint():val(0){}
		mint(signed m):val(norm(m%mod)){}
		mint(long long m):val(norm(m%mod)){}
		mint operator- () const {return -val;}
		bool operator== (const mint& x) const {return val==x.val;}
		bool operator!= (const mint& x) const {return val!=x.val;}
		bool operator< (const mint& x) const {return val<x.val;}
		bool operator<= (const mint& x) const {return val<=x.val;}
		bool operator> (const mint& x) const {return val>x.val;}
		bool operator>= (const mint& x) const {return val>=x.val;}
		mint& operator+= (const mint& x) {return val=(val+x.val>=mod?val+x.val-mod:val+x.val),*this;}
		mint& operator-= (const mint& x) {return val=(val-x.val<0?val-x.val+mod:val-x.val),*this;}
		mint& operator*= (const mint& x) {return val=(static_cast<long long>(val)*x.val%mod),*this;}
		mint pow(long long b) const {mint a(*this),res(1);for(;b;a*=a,b>>=1)if(b&1)res*=a;return res;}
		//	static void exgcd(long long a,long long b,long long& x,long long& y) 
		//  {return b==0?(x=1,y=0):(exgcd(b,a%b,y,x),y-=a/b*x),void();}
		//	mint operator~ () const {long long a,b;return exgcd(val,mod,a,b),a;}
		mint operator~ () const {return pow(mod-2);}
		mint& operator/= (const mint& x) {return *this*=~x;}
		mint operator+ (const mint& x) const {return mint(*this)+=x;}
		mint operator- (const mint& x) const {return mint(*this)-=x;}
		mint operator* (const mint& x) const {return mint(*this)*=x;}
		mint operator/ (const mint& x) const {return mint(*this)/=x;}
		friend std::istream& operator>> (std::istream& in, mint& x) {long long v;return in>>v,x.val=norm(v%mod),in;}
		friend std::ostream& operator<< (std::ostream& out, const mint& x) {return out<<x.val;}
	};
#undef mod
#define Z mint
#define vz vector<Z>
}
using namespace zhr;
namespace IO{
	const int MAXSIZE = 1 << 20;
#define isdigit(x) (x >= '0' && x <= '9')
	char Buf[MAXSIZE], *P1 = Buf, *P2 = Buf;
	char pBuf[MAXSIZE], *PP = pBuf;
#define faster 0
	inline char gc(){
#if faster
		if (P1 == P2) P2 = (P1 = Buf) + fread(Buf, 1, MAXSIZE, stdin);
		return P1 == P2 ? ' ' : *P1++;
#endif 
		return getchar();
	}
	inline void pc(const char &c){
#if faster
		if (PP - pBuf == MAXSIZE) fwrite(pBuf, 1, MAXSIZE, stdout), PP = pBuf;
		*PP++ = c;
#else
		putchar(c);
#endif
	}
	inline void Flush(){
#if faster
		fwrite(pBuf, 1, PP - pBuf, stdout);
		PP = pBuf;
#endif
	}
#define enter pc('\n')
#define space pc(' ')
	inline void read(double& rdx) {double t = 0;int x = 0, s = 0, f = 1;char c;do c = gc();while (!isdigit(c) && c != '-' && c != '.');if (c == '-')f = -1, c = gc();while (isdigit(c) && c != '.') x = (c ^ 48) + (x << 1) + (x << 3), c = gc();if (c == '.') c = gc();else {rdx =  x * f;return;}while (c >= '0' && c <= '9') t = t * 10 + (c ^ 48), s = -~s, c = gc();while (s--) t /= 10;rdx = (x + t) * f;}
	inline void read(char& ch) {ch = gc();while (ch == ' ' || ch == '\n') ch = gc();}
	inline int read() {int x = 0;bool f = 1;char ch = gc();while (!isdigit(ch)) f = ch == '-' ? 0 : 1, ch = gc();while (isdigit(ch)) x = (x << 1) + (x << 3) + (ch ^ 48), ch = gc();return f ? x : -x;}
	inline void outin2(int x){if(x < 0){pc('-'), x = -x;}static int sta[130];int top = 0;do {sta[top++] = x & 1, x >>= 1;} while (x);while (top) pc(sta[--top] + 48);}
	inline void outin2(int x, int y){if(x < 0){pc('-'), x = -x;}static int sta[130];int top = 0;do {sta[top++] = x & 1, x >>= 1;} while (x);while(top < y) sta[top++] = 0;while (top) pc(sta[--top] + 48);}
	inline void write(int x) {if(x < 0){pc('-'), x = -x;}static int sta[50];int top = 0;do {sta[top++] = x % 10, x /= 10;} while (x);while (top) pc(sta[--top] + 48);}
	inline void writesp(int x){write(x);pc(' ');}inline void writesp(Z x){writesp(x.val);}
	inline void writeln(int x){write(x);pc('\n');}inline void writeln(Z x){writeln(x.val);}
}
using namespace IO;
const int N = 3e5 + 7, mod = 998244353;
struct node{
	int x, y;
}p[4], q[4];
int a[4];
inline bool check(){
//	tab;up(1, 3, i) writesp(p[i].x), writesp(p[i].y);enter;
	int _x = p[1].x, _y = p[1].y;
	up(1, 3, i) p[i].x -= _x, p[i].y -= _y;
	up(1, 3, i) q[i].x -= _x, q[i].y -= _y;
	auto qwq = [&](){
		up(1, 3, i) p[i].x += _x, p[i].y += _y;
		up(1, 3, i) q[i].x += _x, q[i].y += _y;
	};
//	up(1, 3, i) writesp(p[i].x), writesp(p[i].y);enter;
//	up(1, 3, i) writesp(q[i].x), writesp(q[i].y);enter;
	bool ok = 0;
	if(p[2].x == q[2].x - q[1].x && p[2].y == q[2].y - q[1].y) ok = 1;
	if(!ok) return qwq(), 0;
	ok = 0;
	if(p[3].x == q[3].x - q[1].x && p[3].y == q[3].y - q[1].y) ok = 1;
	if(!ok) return qwq(), 0;
	int a, b, c, d, n, m;
	a = p[2].x, b = p[3].x, n = q[1].x;
	c = p[2].y, d = p[3].y, m = q[1].y;
	if((b*n-d*m)%(b*c-a*d) == 0 && (a*n-c*m)%(a*d-b*c) == 0){
//		tab;up(1, 3, i) writesp(p[i].x), writesp(p[i].y);enter;
//		tab;up(1, 3, i) writesp(q[i].x), writesp(q[i].y);enter;
//		D((a*n-c*m)/(a*d-b*c), (b*n-d*m)/(b*c-a*d));
		if(((a*n-c*m)/(a*d-b*c) + (b*n-d*m)/(b*c-a*d)) % 2 == 1) return qwq(), 0;
		qwq();
		return 1;
	}
	else return qwq(), 0;
}
inline void rev(int i){
	int nx = 0, ny = 0;
	up(1, 3, j) nx += (i == j ? -1 : 1) * p[j].x;
	up(1, 3, j) ny += (i == j ? -1 : 1) * p[j].y;
	p[i].x = nx, p[i].y = ny;
}
signed main() {
	TTr{
		up(1, 3, i) p[i].x = read(), p[i].y = read();
		up(1, 3, i) q[i].x = read(), q[i].y = read();
		int _x = p[1].x, _y = p[1].y;
		up(1, 3, i) p[i].x -= _x, p[i].y -= _y;
		up(1, 3, i) q[i].x -= _x, q[i].y -= _y;
//		up(1, 3, i) writesp(p[i].x), writesp(p[i].y);enter;
//		up(1, 3, i) writesp(q[i].x), writesp(q[i].y);enter;
		up(1, 3, i) a[i] = i;
		bool res = check();
		do{
			up(1, 3, i) rev(a[i]), res |= check();
			dn(3, 1, i) rev(a[i]);
			if(check()) brk;
//			exit(0);
		}while(next_permutation(a + 1, a + 1 + 3));
		if(res) puts("Yes");
		else puts("No");
	}
	Flush();
	return AC;
}
/*
  7
  0 0 1 0 0 1
  0 0 1 0 0 1
  0 0 1 0 0 1
  1 1 1 0 0 1
  0 0 1 0 0 1
  1 0 2 0 1 1
  0 0 2 0 0 2
  2 2 2 0 0 2
  0 0 2 0 0 2
  1 1 3 1 1 3
  0 0 2 0 0 2
  2 2 4 2 2 4
  0 0 2 0 0 2
  0 0 0 2 2 0
  
*/