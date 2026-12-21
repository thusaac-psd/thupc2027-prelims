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
const int N(2e5 + 5);
int n, a[N], cnt[64][64], ad0[64][64], ad1[64][64];
vector<int> G[64][64];
void clear() {
	for (int i = 1; i <= n; i++) {
		a[i] = 0;
	}
	for (int i = 0; i < 64; i++)
		for (int j = 0; j < 64; j++) {
			G[i][j].clear();
			cnt[i][j] = 0;
			ad0[i][j] = ad1[i][j] = 0;
		}
	n = 0;
}
bool Ad0(int x, int y, int k) {
//	if (k) dbg(x, y, k);
	if (x == 60) return wtln("No"), clear(), 0;
	if (cnt[x + 1][y] < k) if (!Ad0(x + 1, y, (k - cnt[x + 1][y] + 1) / 2)) return 0;
	cnt[x][y] += 2 * k;
	cnt[x + 1][y] -= k;
	ad0[x][y] += k;
	return 1;
}
bool Ad1(int x, int y, int k) {
//	if (k) dbg(x, y, k);
	if (y == 60) return wtln("No"), clear(), 0;
	if (cnt[x][y + 1] < k) if (!Ad1(x, y + 1, (k - cnt[x][y + 1] + 2) / 3)) return 0;
	cnt[x][y] += 3 * k;
	cnt[x][y + 1] -= k;
	ad1[x][y] += k;
	return 1;
}
void work(int testid) {
	rd(n);
	for (int i = 1; i <= n; i++) rd(a[i]);
	int k = a[1];
	while (k % 2 == 0) k /= 2;
	while (k % 3 == 0) k /= 3;
	int ss = accumulate(a + 1, a + n + 1, 0ll);
	for (int i = 1; i <= n; i++) {
		if (a[i] % k != 0) return wtln("No"), clear();
		a[i] /= k;
		int x = 0, y = 0;
		while (a[i] % 2 == 0) a[i] /= 2, x++;
		while (a[i] % 3 == 0) a[i] /= 3, y++;
		if (a[i] != 1) return wtln("No"), clear();
		G[x][y].eb(i);
	}
	ss /= k;
	int x = 0, y = 0;
	while (ss % 2 == 0) ss /= 2, x++;
	while (ss % 3 == 0) ss /= 3, y++;
	if (ss != 1) return wtln("No"), clear();
	cnt[x][y]++;
	for (int i = 59; i >= 0; i--) {
		for (int j = 0; j <= 60; j++) {
			if (!Ad0(i, j, cnt[i + 1][j])) return;
		}
		for (int j = 0; j <= 60; j++) {
			if (cnt[i][j] < G[i][j].size()) {
//				dbg(G[i][j].size() - cnt[i][j]);
				if (!Ad1(i, j, (G[i][j].size() - cnt[i][j] + 2) / 3)) return;
//				dbg(G[i][j].size() - cnt[i][j]);
			}
			cnt[i][j] -= G[i][j].size();
		}
	}
	wtln("Yes");
	vector<vector<int> > ops;
	for (int i = 0; i < 60; i++) {
		for (int j = 0; j < 60; j++) {
			while (ad0[i][j]--) {
				int u = G[i][j].back(); G[i][j].pop_back();
				int v = G[i][j].back(); G[i][j].pop_back();
				ops.eb(vector<int>{u, v});
				G[i + 1][j].eb(min(u, v));
			}
			while (ad1[i][j]--) {
				int u = G[i][j].back(); G[i][j].pop_back();
				int v = G[i][j].back(); G[i][j].pop_back();
				int w = G[i][j].back(); G[i][j].pop_back();
				ops.eb(vector<int>{u, v, w});
				G[i][j + 1].eb(min({u, v, w}));
			}
		}
	}
	wtln(ops.size());
	for (auto &v: ops) {
		wt(v.size(), ' ');
		for (auto &w : v) wt(w, ' ');
		wtln();
	}
	clear();
}
bool Med;
signed main() {
	//	cin.tie(0), cout.tie(0)->sync_with_stdio(0);
	cerr << (&Mbg-&Med)/1024.0/1024 << " MB\n\n";
	//	freopen("t1\\sample4.in", "r", stdin);
	//	freopen("t1\\out.txt", "w", stdout);
	//	init(N-5);
	int T(1);
	rd(T);
	clock_t st = clock();
	for (int i = 1; i <= T; i++) work(i);
	cerr << "\n\n";
	cerr << (clock()-st)/1.0/CLOCKS_PER_SEC << " s\n";
	return 0;
}
/*

*/