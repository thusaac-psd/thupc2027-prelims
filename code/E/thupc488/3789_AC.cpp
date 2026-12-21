#include <bits/stdc++.h>
//#include <atcoder/convolution.hpp>
#define int long long
#define IL __attribute__((always_inline)) inline
#define ldb long double
#define fs first
#define sc second
#define pb push_back
#define eb emplace_back
#define ep emplace
#define all(x) (x).begin(), (x).end()
using namespace std;
typedef unsigned __int128 u128;
typedef __int128 i128;
typedef unsigned long long u64;
typedef long long i64;
typedef unsigned u32;
#define DEBUG 1
namespace FastIO{
#define FASTIO
#if defined(__linux__) || defined(__APPLE__)
#define gc() getchar_unlocked()
#define pc(c) putchar_unlocked(c)
#elif defined(_WIN32)
#define gc() _getchar_nolock()
#define pc(c) _putchar_nolock(c)
#else
#define gc() getchar()
#define pc(c) putchar(c)
#endif
#define CHK() if (c==EOF)return 0
	template<typename T>
	IL typename enable_if<is_integral<T>::value,bool>::type
	_rd(T&x){
		x=0;signed c=gc();CHK();bool n=0;
		while(c<48||c>57){n|=c=='-',c=gc();CHK();}
		while(48<=c&&c<=57)x=(x<<3)+(x<<1)+(c^48),c=gc();
		return x=n?-x:x,1;
	}
	IL bool _rd(char&c){c=gc();CHK();while(isspace(c)){c=gc();CHK();}return 1;}
	IL bool _rd(string&s){
		s.clear();signed c=gc();CHK();while(isspace(c)){c=gc();CHK();}
		while(!isspace(c)&&c!=EOF)s.pb((char)c),c=gc();return 1;
	}
	IL bool rd(){return 1;}
	template<typename...U>
	IL bool rd(U&...y){return(_rd(y)&&...);}
	template<typename T>
	inline typename enable_if<is_integral<T>::value,void>::type
	_wt(T x,char c=0) {
		if(x<0)pc('-'),x=-x;if(x>9)_wt(x/10);
		pc((char)(48|(x%10)));if(c)pc(c);
	}
	IL void _wt(char c){pc(c);}
	IL void _wt(string s){for(char&v:s)pc(v);}
	inline void wt(){}
	template<typename T,typename...U>
	inline void wt(T x,U...y){_wt(x);if constexpr(sizeof...(y))wt(y...);}
#define wtln(...) wt(__VA_ARGS__), pc('\n')
#if !DEBUG
#define dbg(...) do {} while(0)
#else
#define dbg(...) (cerr<<"[L"<<__LINE__<<"] ", _dbg(#__VA_ARGS__,__VA_ARGS__))
#endif
	void _dbg(const char*){cerr<<'\n';}
	template<class T,class...U>
	void _dbg(const char*s,T x,U...y){
		while(*s&&*s!=',')cerr<<*s++;cerr<<"="<<x;
		(*s==',')?(cerr<<", ",_dbg(s+1,y...)):void(cerr<<'\n');
	}
#undef CHK
}
using namespace FastIO;
bool Mbg;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef pair<int, int> pii;
#define popc(x) __builtin_popcountll(x)

void work(int testid) {
	int n;
	cin >> n;
	int k = (n + 1) / 2, len = n / 2;
	cout << k << endl;
	for (int i = 1; i <= k; i++) cout << i + 1 << ' ' << i + len << endl;
	string s;
	cin >> s;
	int c0 = 0;
	for (auto &v: s) c0 += v == '0';
	if (c0 == k) cout << 1 << endl;
	else {
		int c1 = k - c0;
		if (s[0] == '1') {
			cout << c1 + 1 << endl;
		} else {
			cout << n + 1 - c1 << endl;
		}
	}
}
bool Med;
signed main() {
	//	cin.tie(0), cout.tie(0)->sync_with_stdio(0);
	cerr << (&Mbg-&Med)/1024.0/1024 << " MB\n\n";
	//	freopen("t1\\sample4.in", "r", stdin);
	//	freopen("t1\\out.txt", "w", stdout);
	//	init(N-5);
	int T(1);
//	rd(T);
	clock_t st = clock();
	for (int i = 1; i <= T; i++) work(i);
	cerr << "\n\n";
	cerr << (clock()-st)/1.0/CLOCKS_PER_SEC << " s\n";
	return 0;
}
/*

*/