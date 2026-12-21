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
			std::map <int, int> mp1, mp2;
			for(int i = 1; i <= n; i++) if(dis[rt][i] > K)
			{
				mp1[a[i] + dis[rt][i] - K]++;
				mp2[a[i] - dis[rt][i] + K]++;
			}
			for(int l = 1, r; l <= n; l = r + 1)
			{
				for(r = l; r < n && a[p[l]] == a[p[r + 1]]; r++);
				int c = 0;
				for(int i = l; i <= r; i++) if(dis[rt][p[i]] == K) c++;
				if(c == 0) continue;
				int cL = mp1[a[p[l]]], cR = mp2[a[p[l]]];
				if(c == 1)
				{
					plus_(ans, 1ll * cL * cR % mod); 
					continue;
				}
				plus_(ans, pow2[c]);
				plus_(ans, mod - 1);
				plus_(ans, mod - c);
				plus_(ans, mod - 1ll * c * (c - 1) / 2 % mod);

				plus_(ans, 1ll * pow2[c] * (cL + cR) % mod);
				plus_(ans, mod - 1ll * (c + 1) * (cL + cR) % mod);

				int v = 1ll * cL * cR % mod;
				plus_(ans, 1ll * pow2[c] * v % mod);
				plus_(ans, mod - v);
			}
		}
	}
	print(ans, '\n');
}

void init()
{
	for(int i = pow2[0] = 1; i < N; i++) pow2[i] = sm(pow2[i - 1] + pow2[i - 1]);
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