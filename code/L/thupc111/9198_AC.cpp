#include <cstdio>
#include <cstring>
#include <algorithm>
#include <numeric>
#include <vector>
#include <queue>
#include <map>
#include <cmath>
#include <cctype>
#include <set>
#include <iostream>

char _ST_;

namespace uvu
{
#define LOCAL ____________DONT_DEFINE_ME____________
#define ll long long
#define inf 0x3f3f3f3f
// #define int long long
// #define inf 0x3f3f3f3f3f3f3f3fll
#define infll 0x3f3f3f3f3f3f3f3fll
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define gline debug("now is #%d\n", __LINE__)
#define pii std::pair <int, int>
#define mkp std::make_pair
#define fi first
#define se second
const int BUFSIZE = (1 << 20);
char ibuf[BUFSIZE], *iS = ibuf, *iT = ibuf;
char obuf[BUFSIZE], *oS = obuf, *oT = obuf + BUFSIZE;
char getc()
{
#ifdef LOCAL
	return getchar();
#else
	if(iS == iT) iT = (iS = ibuf) + fread(ibuf, 1, BUFSIZE, stdin);
	return iS == iT ? EOF : *iS++;
#endif
#define getchar ERR
}

void Flush() { fwrite(obuf, 1, oS - obuf, stdout); oS = obuf; }
struct Flusher { ~Flusher(){ Flush(); } }iamflusher;

void putc(char c)
{
#ifdef LOCAL
	putchar(c);
#else
	*oS++ = c;
	if(oS == oT) Flush();
#endif
#define putchar ERR
}

template <typename T = int> T read()
{
	T x = 0, f = 1; char c = getc();
	for(; !isdigit(c); c = getc()) if(c == '-') f = -1;
	for(;  isdigit(c); c = getc()) x = (x << 3) + (x << 1) + (c ^ 48);
	return x * f;
}

template <typename T> void print(T x, char c)
{
static int sta[BUFSIZE], top;
	top = 0;
	if(x < 0) putc('-'), x = -x;
	if(!x) sta[top = 1] = 0;
	for(; x; x /= 10) sta[++top] = x % 10;
	for(; top; ) putc(sta[top--] ^ 48);
	if(c) putc(c);
}

int readstr(char *s, int base)
{
	int idx = base - 1; char c = getc();
	for(; !(isdigit(c) || isalpha(c) || c == '#' || c == '.'); c = getc());
	for(;   isdigit(c) || isalpha(c) || c == '#' || c == '.' ; c = getc()) s[++idx] = c;
	return idx - base + 1;
}

void printf(const char *s) { for(; *s; s++) putc(*s); }
template <typename T, typename ... Args>
void printf(const char *s, T x, Args ... rest)
{
	for(; *s; s++)
	{
		if(*s != '%') { putc(*s); continue; }
		s++; if(*s == 'd') print(x, 0);
		else if(*s == 'c') putc(x);
		printf(s + 1, rest ...);
		return;
	}
}

template <typename T> void ckmax(T &x, T y) { x = x > y ? x : y; }
template <typename T> void ckmin(T &x, T y) { x = x < y ? x : y; }
// #define mod 998244353
#define mod 1000000007
int sm(int x) { return x >= mod ? x - mod : x; }
void plus_(int &x, int y) { x = sm(x + y); }
void mul_(int &x, int y) { x = 1ll * x * y % mod; }
int ksm(int a, int b) { int res = 1; for(; b; b >>= 1, mul_(a, a)) if(b & 1) mul_(res, a); return res; }

#define N 2010
int n, a[N], K;
int h[N], e[N << 1], ne[N << 1], idx = -1;
void add_edge(int x, int y) { ne[++idx] = h[x], h[x] = idx, e[idx] = y; }
void add(int x, int y) { add_edge(x, y), add_edge(y, x); }
int ans;
int dis[N][N];
int inv[N];

void dfs0(int k, int fa, int *dis)
{
	for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa) dis[e[i]] = dis[k] + 1, dfs0(e[i], k, dis);
}

void dfs1(int k, int fa, int t, int val, int c)
{
	if(a[k] == t) 
	{
		c++; 
		// printf("k = %d, += %d - %d\n", k, val, 1);
		if(c != 1)
			plus_(ans, sm(val + mod - 1));
		mul_(val, 2);
	}
	for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa) dfs1(e[i], k, t + 1, val, c + 1);
}

int pow2[N];
int p[N];
int from[N];
void dfs2(int k, int fa)
{
	for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa) from[e[i]] = from[k], dfs2(e[i], k);
}

void calc1(int rt)
{
	from[rt] = rt;
	for(int i = h[rt]; ~i; i = ne[i]) from[e[i]] = e[i], dfs2(e[i], rt);
	std::map <int, std::vector <int> > mp1, mp2;
	for(int i = 1; i <= n; i++) if(dis[rt][i] > K)
	{
		mp1[a[i] + dis[rt][i] - K].push_back(i);
		mp2[a[i] - dis[rt][i] + K].push_back(i);
	}
	for(int l = 1, r; l <= n; l = r + 1)
	{
		for(r = l; r < n && a[p[l]] == a[p[r + 1]]; r++);
		int c = 0; std::vector <int> vec;
		for(int i = l; i <= r; i++) if(dis[rt][p[i]] == K)
			vec.push_back(p[i]);
		if(vec.empty()) continue;
		int v = a[p[l]];
		// for(int x : mp1[v]) vec.push_back(x);
		// for(int x : mp2[v]) vec.push_back(x);
		if((int)vec.size() <= 2) continue;
		// printf("v = %d, vec : ", v);
		// for(int x : vec) print(x, ' ');
		// putc('\n');
static int dp[2][4][4];
		for(int i = 0; i < 2; i++) for(int j = 0; j < 4; j++) for(int k = 0; k < 4; k++)
			dp[i][j][k] = 0;
		int op = 0;
		dp[op][0][0] = 1;
		std::sort(vec.begin(), vec.end(), [&](int x, int y) -> bool { return from[x] < from[y]; });
		for(int l = 0, r; l < (int)vec.size(); l = r + 1)
		{
			for(r = l; r + 1 < (int)vec.size() && from[vec[r + 1]] == from[vec[r]]; r++);
			op ^= 1;
			// printf("op = %d [%d]\n", op, from[vec[l]]);
			for(int j = 0; j < 4; j++) for(int k = 0; k < 4; k++) if(dp[op ^ 1][j][k]) 
				plus_(dp[op][j][k], dp[op ^ 1][j][k]);
			for(int _ = l; _ <= r; _++)
			{
				int x = vec[_];
				for(int j = 0; j < 4; j++) for(int k = 0; k < 4; k++) if(dp[op ^ 1][j][k])
				{
					if(a[x] == v) plus_(dp[op][std::min(j + 1, 3)][k], dp[op ^ 1][j][k]);
					else if(a[x] > v && !(k & 1)) 
						plus_(dp[op][std::min(j + 1, 3)][k | 1], dp[op ^ 1][j][k]);
					else if(a[x] < v && !(k & 2)) 
						plus_(dp[op][std::min(j + 1, 3)][k | 2], dp[op ^ 1][j][k]);
				}
			}
			// for(int j = 0; j < 4; j++) for(int k = 0; k < 4; k++) if(dp[op][j][k])
			// 	printf("dp[%d][%d] = %d\n", j, k, dp[op][j][k]);
			for(int j = 0; j < 4; j++) for(int k = 0; k < 4; k++) 
				dp[op ^ 1][j][k] = 0;
		}
		for(int k = 0; k < 4; k++)
			plus_(ans, dp[op][3][k]);
	}
}

int sta[N], top;
int sz[N];

void dfs3(int k, int fa, int rt)
{
	sta[top++] = k;
	// printf("k = %d, top = %d, v = [%d %d]\n", k, top - 1 - K, a[k], a[rt] + dis[k][rt] - 2 * K);
	if(top - 1 - K >= 0 && a[k] == a[rt] + dis[k][rt] - 2 * K) 
	{
		// printf("ovo %d [%d %d]\n", sta[top - K], dis[rt][k], 2 * K);
		if(dis[rt][k] < 2 * K);
		else if(dis[rt][k] > 2 * K)
			sz[sta[top - K]]++;
		else if(k > rt) sz[sta[top - K]]++;
	}
	for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa) dfs3(e[i], k, rt);
	top--;
}

void dfs4(int k, int fa, int d, int val)
{
	if(d < 0)
	{
		int all = 1, tot = 0;
		for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa)
			mul_(all, sz[e[i]] + 1), plus_(tot, sz[e[i]]);
		plus_(all, mod - 1);

		plus_(ans, 1ll * val * all % mod);
		plus_(ans, mod - tot);
	}
	
	if(d <= 0)
	{
		int all = 1;
		for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa)
			mul_(all, sz[e[i]] + 1);
		for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa)
		{
			int v = 1ll * all * inv[sz[e[i]] + 1] % mod * val % mod;
			dfs4(e[i], k, d - 1, v);
		}
	}
	else if(d > 0)
	{
		for(int i = h[k]; ~i; i = ne[i]) if(e[i] != fa)
			dfs4(e[i], k, d - 1, val);
	}
}

void calc2(int rt)
{
	for(int i = 1; i <= n; i++) sz[i] = 0;
	dfs3(rt, 0, rt);
	// for(int i = 1; i <= n; i++) printf("rt = %d, sz[%d] = %d\n", rt, i, sz[i]);
	dfs4(rt, 0, K, 1);
}

void solve()
{
	// memset(h, idx = -1, sizeof(h));
	n = read(), K = read(); 
	for(int i = 1; i <= n; i++) h[i] = idx = -1;
	for(int i = 1; i < n; i++) add(read(), read());
	for(int i = 1; i <= n; i++) a[i] = read();
	for(int i = 1; i <= n; i++)	dfs0(i, 0, dis[i]);
	ans = n;
	for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++)
		if(abs(a[i] - a[j]) == dis[i][j] + K)
			ans++;
	for(int i = 1; i <= n; i++) p[i] = i;
	std::sort(p + 1, p + 1 + n, [&](int x, int y) -> bool { return a[x] < a[y]; });
	ans %= mod;
	if(K == 0)
	{
		for(int k = 1; k <= n; k++) 
		{
			for(int i = h[k]; ~i; i = ne[i]) 
				dfs1(e[i], k, a[k] + 1, 1, 0);
		}
	}
	if(K < 0 && !(K & 1))
	{
		K = -K; K >>= 1;
		for(int rt = 1; rt <= n; rt++)
		{
			// printf("before rt = %d, ans = %d\n", rt, ans);
			calc1(rt);
		}

		for(int rt = 1; rt <= n; rt++)
		{
			// printf("before rt = %d, ans = %d\n", rt, ans);
			calc2(rt);
		}
		
	}
	print(ans, '\n');
}

void init()
{
	for(int i = pow2[0] = 1; i < N; i++) pow2[i] = sm(pow2[i - 1] + pow2[i - 1]);
	for(int i = 1; i < N; i++) inv[i] = ksm(i, mod - 2);
}


char _ED_;

void mian()
{
	debug("%.3f MB\n", abs(&_ST_ - &_ED_) / 1024.0 / 1024);
	init();
	for(int T = read(); T; solve(), T--);
}

#ifdef int
	#undef int
#endif
}

int main()
{
#ifdef NGG
	freopen("tmp.in", "r", stdin);
	freopen("tmp.out", "w", stdout);
#endif
	uvu::mian(); return 0;
}