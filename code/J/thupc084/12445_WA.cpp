// #pragma GCC optimize(2, 3, "Ofast", "inline", "unroll-loops")
#include <bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define pii pair<int, int>
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define pb push_back
#define m_p make_pair
#define fi first
#define se second
#define pcnt __builtin_popcountll
#define lerr cerr << "[line " << __LINE__ << "]: "
using namespace std;
const int inf = (sizeof(int) == 4 ? 0x3f3f3f3f : 0x3f3f3f3f3f3f3f3f);
const int mod = 998244353;
const ld eps = 1e-9;
template<typename T> inline void chkmin(T &x, T y) { if (y < x) x = y; }
template<typename T> inline void chkmax(T &x, T y) { if (x < y) x = y; }
inline void inc(int &x, int y) { x = (x + y >= mod ? x + y - mod : x + y); }
inline void dec(int &x, int y) { x = (x < y ? x - y + mod : x - y); }
inline void mul(int &x, ll y) { x = x * y % mod; }
inline int add(int x, int y) { return (x + y >= mod ? x + y - mod : x + y); }
inline int sub(int x, int y) { return (x < y ? x - y + mod : x - y); }
ll ksm(ll a, int b)
{
	a %= mod;
	ll t = 1;
	while (b > 0)
	{
		if (b & 1) t = t * a % mod;
		a = a * a % mod, b >>= 1;
	}
	return t;
}
ll ksm(ll a, int b, int p)
{
	a %= p;
	ll t = 1;
	while (b > 0)
	{
		if (b & 1) t = t * a % p;
		a = a * a % p, b >>= 1;
	}
	return t;
}
bool Mbe;
mt19937 rng(time(0));
const int N = 2e5 + 10, M = 2e5 + 10, K = 30;
ll fac[N], invfac[N];
void init(int n)
{
	if (n >= N)
	{
		cerr << "Out of bounds!" << endl;
		return;
	}
	fac[0] = 1;
	for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % mod;
	invfac[n] = ksm(fac[n], mod - 2);
	for (int i = n - 1; i >= 0; i--) invfac[i] = invfac[i + 1] * (i + 1) % mod;
}
inline ll inv(ll n) { return ksm(n, mod - 2); }
inline ll inv_fast(int n) { return fac[n - 1] * invfac[n] % mod; }
inline ll A(int n, int m)
{
	if (m < 0 || m > n) return 0;
	return fac[n] * invfac[n - m] % mod;
}
inline ll C(int n, int m)
{
	if (m < 0 || m > n) return 0;
	return fac[n] * invfac[m] % mod * invfac[n - m] % mod;
}
inline ll lowbit(ll x) { return x & -x; }
struct Bit
{
	int t[N];
	Bit() { memset(t, 0, sizeof(t)); }
	void clear(int n) { for (int i = 1; i <= n; i++) t[i] = 0; }
	void clear_id(int x) { while (x < N) t[x] = 0, x += lowbit(x); }
	void add(int x, int y) { while (x < N) t[x] += y, x += lowbit(x); }
	int query(int x)
	{
		int ans = 0;
		while (x >= 1) ans += t[x], x -= lowbit(x);
		return ans;
	}
	void add(int l, int r, int x)
	{
		if (l > r) return;
		add(l, x);
		add(r + 1, -x);
	}
	int query(int l, int r) { return (l > r ? 0 : query(r) - query(l - 1)); }
	int kth(int k)
	{
		if (k == 0) return 0;
		int res = 0;
		for (int i = __lg(N); i >= 0; i--) if ((res | (1 << i)) < N && t[res | (1 << i)] < k) res |= (1 << i), k -= t[res];
		return res + 1;
	}
};
struct Sgt
{
	struct Node
	{
		int len;
		ll sum, hs;
		Node(int len = 1, ll sum = 0, ll hs = 0) : len(len), sum(sum), hs(hs) {}
		friend Node operator + (Node x, Node y)
		{
			return {x.len + y.len, x.sum + y.sum, x.hs + y.hs};
		}
	};
	struct Tag
	{
		int cnt;
		ll tag, ht;
		Tag(int cnt = 0, ll tag = 0, ll ht = 0) : cnt(cnt), tag(tag), ht(ht) {}
		friend Tag operator + (Tag x, Tag y)
		{
			return {x.cnt + y.cnt, x.tag + y.tag, x.ht + x.tag * y.cnt + y.ht};
		}
	};
	friend Node operator * (Node x, Tag y)
	{
		return {x.len, x.sum + x.len * y.tag, x.hs + x.sum * y.cnt + x.len * y.ht};
	}
	Node w[N << 2];
	Tag t[N << 2];
	void maketag(int u, Tag x)
	{
		w[u] = w[u] * x;
		t[u] = t[u] + x;
	}
	void pushdown(int u)
	{
		maketag(u << 1, t[u]);
		maketag(u << 1 | 1, t[u]);
		t[u] = Tag();
	}
	void pushup(int u)
	{
		w[u] = w[u << 1] + w[u << 1 | 1];
	}
	void build(int u, int L, int R)
	{
		t[u] = Tag();
		if (L == R)
		{
			w[u] = Node();
			return;
		}
		int M = L + R >> 1;
		build(u << 1, L, M);
		build(u << 1 | 1, M + 1, R);
		pushup(u);
	}
	void update(int u, int L, int R, int l, int r, Tag x)
	{
		if (l <= L && R <= r)
		{
			maketag(u, x);
			return;
		}
		int M = L + R >> 1;
		pushdown(u);
		if (l <= M) update(u << 1, L, M, l, r, x);
		if (r > M) update(u << 1 | 1, M + 1, R, l, r, x);
		pushup(u);
	}
	Node query(int u, int L, int R, int l, int r)
	{
		if (l <= L && R <= r) return w[u];
		int M = L + R >> 1;
		pushdown(u);
		if (r <= M) return query(u << 1, L, M, l, r);
		else if (l > M) return query(u << 1 | 1, M + 1, R, l, r);
		else return query(u << 1, L, M, l, r) + query(u << 1 | 1, M + 1, R, l, r);
	}
};
struct Lichao
{
	struct Line
	{
		ll k, b;
		ll operator () (ll x) { return k * x + b; }
	};
	Line w[N];
	int tot, ls[N], rs[N];
	Lichao() { tot = 0; }
	void clear() { tot = 0; }
	void update(int &u, int L, int R, Line f)
	{
		if (!u)
		{
			u = ++tot;
			ls[u] = rs[u] = 0, w[u] = f;
			return;
		}
		int M = L + R >> 1;
		if (f(M) > w[u](M)) swap(w[u], f);
		if (f(L) > w[u](L)) update(ls[u], L, M, f);
		if (f(R) > w[u](R)) update(rs[u], M + 1, R, f);
	}
	ll query(int u, int L, int R, int x)
	{
		if (!u) return -inf;
		if (L == R) return w[u](x);
		int M = L + R >> 1;
		if (x <= M) return max(w[u](x), query(ls[u], L, M, x));
		else return max(w[u](x), query(rs[u], M + 1, R, x));
	}
};
struct FHQ
{
	struct Node
	{
		int l, r, siz, val;
		ll sum;
		unsigned rnd;
		Node(int l = 0, int r = 0, int siz = 0, int val = 0, ll sum = 0, unsigned rnd = 0) : l(l), r(r), siz(siz), val(val), sum(sum), rnd(rnd) {}
	} t[N];
	int tot;
	FHQ() { tot = 0; }
	void clear() { tot = 0; }
	int New(int val)
	{
		t[++tot] = {0, 0, 1, val, val, rng()};
		return tot;
	}
	void pushup(int x)
	{
		t[x].siz = t[t[x].l].siz + t[t[x].r].siz + 1;
		t[x].sum = t[t[x].l].sum + t[t[x].r].sum + t[x].val;
	}
	void split(int p, int val, int &x, int &y)
	{
		if (!p)
		{
			x = y = 0;
			return;
		}
		if (t[p].val <= val)
		{
			x = p;
			split(t[p].r, val, t[x].r, y);
		}
		else
		{
			y = p;
			split(t[p].l, val, x, t[y].l);
		}
		pushup(p);
	}
	void splitk(int p, int k, int &x, int &y)
	{
		if (!p)
		{
			x = y = 0;
			return;
		}
		if (t[t[p].l].siz < k)
		{
			x = p;
			splitk(t[p].r, k - t[t[p].l].siz - 1, t[x].r, y);
		}
		else
		{
			y = p;
			splitk(t[p].l, k, x, t[y].l);
		}
		pushup(p);
	}
	int merge(int x, int y)
	{
		if (!x || !y) return x + y;
		if (t[x].rnd < t[y].rnd)
		{
			t[x].r = merge(t[x].r, y);
			pushup(x);
			return x;
		}
		else
		{
			t[y].l = merge(x, t[y].l);
			pushup(y);
			return y;
		}
	}
	void insert(int &x, int y)
	{
		if (!x)
		{
			x = y;
			return;
		}
		if (t[y].rnd < t[x].rnd)
		{
			split(x, t[y].val, t[y].l, t[y].r);
			x = y;
			pushup(x);
			return;
		}
		if (t[y].val < t[x].val) insert(t[x].l, y);
		else insert(t[x].r, y);
		pushup(x);
	}
	void ins(int &x, int val)
	{
		insert(x, New(val));
	}
	void del(int &x, int val)
	{
		if (!x) return;
		if (val == t[x].val)
		{
			x = merge(t[x].l, t[x].r);
			return;
		}
		if (val < t[x].val) del(t[x].l, val);
		else del(t[x].r, val);
		pushup(x);
	}
	int rnk(int &rt, int val)
	{
		int x, y;
		split(rt, val - 1, x, y);
		int ans = t[x].siz + 1;
		rt = merge(x, y);
		return ans;
	}
	int kth(int &rt, int k)
	{
		int x, y, z;
		splitk(rt, k - 1, x, y);
		splitk(y, 1, y, z);
		int ans = t[y].val;
		rt = merge(x, merge(y, z));
		return ans;
	}
	int pre(int &rt, int val)
	{
		int x, y, z;
		split(rt, val - 1, x, z);
		if (t[x].siz == 0)
		{
			rt = merge(x, z);
			return -inf;
		}
		splitk(x, t[x].siz - 1, x, y);
		int ans = t[y].val;
		rt = merge(merge(x, y), z);
		return ans;
	}
	int nxt(int &rt, int val)
	{
		int x, y, z;
		split(rt, val, x, y);
		if (t[y].siz == 0)
		{
			rt = merge(x, y);
			return inf;
		}
		splitk(y, 1, y, z);
		int ans = t[y].val;
		rt = merge(x, merge(y, z));
		return ans;
	}
};
struct ACAM
{
	int tot, rt, t[N][K], cnt[N], ed[N], fail[N];
	ACAM()
	{
		tot = rt = 0, fail[rt] = 0;
		memset(t, 0, sizeof(t));
		memset(cnt, 0, sizeof(cnt));
		memset(ed, 0, sizeof(ed));
	}
	void clear()
	{
		for (int i = rt; i <= tot; i++)
		{
			memset(t[i], 0, sizeof(t[i]));
			cnt[i] = ed[i] = 0;
		}
		tot = rt, fail[rt] = 0;
	}
	int ask(char c)
	{
		if (c >= 'a' && c <= 'z') return c - 'a';
		if (c >= 'A' && c <= 'Z') return c - 'A' + 26;
		return c - '0' + 52;
	}
	void insert(const string &s)
	{
		int x = rt;
		for (int i = 0; i < s.size(); i++)
		{
			cnt[x]++;
			int y = ask(s[i]);
			if (!t[x][y]) t[x][y] = ++tot;
			x = t[x][y];
		}
		cnt[x]++, ed[x]++;
	}
	int find(const string &s)
	{
		int x = rt;
		for (int i = 0; i < s.size(); i++)
		{
			int y = ask(s[i]);
			if (!t[x][y]) return 0;
			x = t[x][y];
		}
		return ed[x];
	}
	void get_fail()
	{
		queue<int> q;
		for (int i = 0; i < K; i++) if (t[rt][i])
		{
			fail[t[rt][i]] = rt;
			q.push(t[rt][i]);
		}
		while (!q.empty())
		{
			int x = q.front();
			q.pop();
			for (int i = 0; i < K; i++)
			{
				if (t[x][i])
				{
					fail[t[x][i]] = t[fail[x]][i];
					q.push(t[x][i]);
				}
				else t[x][i] = t[fail[x]][i];
			}
		}
	}
};
struct SA
{
	string s;
	int n, sa[N], rk[N << 1], oldsa[N], oldrk[N << 1], cnt[N], height[N], f[__lg(N) + 1][N];
	void init()
	{
		n = s.size();
		int m = 127;
		s = " " + s;
		sa[0] = rk[0] = oldrk[0] = 0;
		for (int i = n + 1; i <= 2 * n; i++) rk[i] = oldrk[i] = 0;
		for (int i = 0; i <= m; i++) cnt[i] = 0;
		for (int i = 1; i <= n; i++) cnt[rk[i] = s[i]]++;
		for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
		for (int i = n; i >= 1; i--) sa[cnt[rk[i]]--] = i;
		for (int i = 1; i <= n; i++) oldrk[i] = rk[i];
		int p = 0;
		for (int i = 1; i <= n; i++)
		{
			if (oldrk[sa[i]] == oldrk[sa[i - 1]]) rk[sa[i]] = p;
			else rk[sa[i]] = ++p;
		}
		for (int k = 1; k < n && p < n; k <<= 1, m = p)
		{
			for (int i = 0; i <= m; i++) cnt[i] = 0;
			for (int i = 1; i <= n; i++) cnt[rk[(oldsa[i] = sa[i]) + k]]++;
			for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
			for (int i = n; i >= 1; i--) sa[cnt[rk[oldsa[i] + k]]--] = oldsa[i];
			for (int i = 0; i <= m; i++) cnt[i] = 0;
			for (int i = 1; i <= n; i++) cnt[rk[oldsa[i] = sa[i]]]++;
			for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
			for (int i = n; i >= 1; i--) sa[cnt[rk[oldsa[i]]]--] = oldsa[i];
			for (int i = 1; i <= n; i++) oldrk[i] = rk[i];
			p = 0;
			for (int i = 1; i <= n; i++)
			{
				if (oldrk[sa[i]] == oldrk[sa[i - 1]] && oldrk[sa[i] + k] == oldrk[sa[i - 1] + k]) rk[sa[i]] = p;
				else rk[sa[i]] = ++p;
			}
		}
		for (int i = 1, k = 0; i <= n; i++)
		{
			if (rk[i] == 1) continue;
			if (k > 0) k--;
			while (i + k <= n && sa[rk[i] - 1] + k <= n && s[i + k] == s[sa[rk[i] - 1] + k]) k++;
			height[rk[i]] = k;
		}
		for (int i = 1; i <= n; i++) f[0][i] = height[i];
		for (int i = 1; (1 << i) <= n; i++) for (int j = 1; j <= n - (1 << i) + 1; j++) f[i][j] = min(f[i - 1][j], f[i - 1][j + (1 << i - 1)]);
	}
	int lcp(int x, int y)
	{
		if (x == y) return n - x + 1;
		x = rk[x], y = rk[y];
		if (x > y) swap(x, y);
		int k = __lg(y - x++);
		return min(f[k][x], f[k][y - (1 << k) + 1]);
	}
};
struct SAM
{
	int tot, last, t[N << 1][K], len[N << 1], fa[N << 1];
	SAM()
	{
		memset(t, 0, sizeof(t));
		tot = last = 0, len[0] = 0, fa[0] = -1;
	}
	void clear()
	{
		for (int i = 0; i <= tot; i++) memset(t[i], 0, sizeof(t[i]));
		tot = last = 0, len[0] = 0, fa[0] = -1;
	}
	void insert(int c)
	{
		int cur = ++tot;
		len[cur] = len[last] + 1;
		int p = last;
		while (p != -1 && !t[p][c])
		{
			t[p][c] = cur;
			p = fa[p];
		}
		if (p == -1) fa[cur] = 0;
		else
		{
			int q = t[p][c];
			if (len[q] == len[p] + 1) fa[cur] = q;
			else
			{
				int x = ++tot;
				memcpy(t[x], t[q], sizeof(t[q]));
				len[x] = len[p] + 1, fa[x] = fa[q];
				while (p != -1 && t[p][c] == q)
				{
					t[p][c] = x;
					p = fa[p];
				}
				fa[q] = fa[cur] = x;
			}
		}
		last = cur;
	}
};
struct PAM
{
	int tot, last, n, ch[N], t[N][K], len[N], fail[N], d[N], slink[N];
	int New(int l)
	{
		tot++;
		memset(t[tot], 0, sizeof(t[tot]));
		len[tot] = l;
		return tot;
	}
	PAM()
	{
		tot = -1, last = 0, ch[n = 0] = -1;
		New(0), New(-1);
		fail[0] = fail[1] = 1, d[0] = d[1] = 0;
	}
	void clear()
	{
		tot = -1, last = 0, ch[n = 0] = -1;
		New(0), New(-1);
		fail[0] = fail[1] = 1, d[0] = d[1] = 0;
	}
	int get_fail(int x)
	{
		while (ch[n - len[x] - 1] != ch[n]) x = fail[x];
		return x;
	}
	void insert(int c)
	{
		ch[++n] = c;
		int p = get_fail(last);
		if (!t[p][c])
		{
			int x = New(len[p] + 2);
			fail[x] = t[get_fail(fail[p])][c];
			t[p][c] = x;
			d[x] = len[x] - len[fail[x]];
			slink[x] = (d[x] == d[fail[x]] ? slink[fail[x]] : fail[x]);
		}
		last = t[p][c];
	}
};
struct slpf
{
	int tot, fa[N], dep[N], siz[N], son[N], top[N], dfn[N], rnk[N];
	vi v[N];
	slpf() { tot = 0, fa[0] = dep[0] = siz[0] = 0; }
	void clear(int n)
	{
		tot = 0;
		for (int i = 1; i <= n; i++) v[i].clear();
	}
	void dfs1(int x, int f)
	{
		fa[x] = f, dep[x] = dep[f] + 1, siz[x] = 1, son[x] = 0;
		for (auto i : v[x])
		{
			if (i == f) continue;
			dfs1(i, x);
			siz[x] += siz[i];
			if (siz[i] > siz[son[x]]) son[x] = i;
		}
	}
	void dfs2(int x, int f)
	{
		top[x] = f, dfn[x] = ++tot, rnk[tot] = x;
		if (!son[x]) return;
		dfs2(son[x], f);
		for (auto i : v[x]) if (i != fa[x] && i != son[x]) dfs2(i, i);
	}
	int lca(int x, int y)
	{
		while (top[x] != top[y])
		{
			if (dep[top[x]] > dep[top[y]]) x = fa[top[x]];
			else y = fa[top[y]];
		}
		return (dep[x] < dep[y] ? x : y);
	}
};
struct Tarjan
{
	vi v[N];
	int tot, cnt, dfn[N], low[N], col[N];
	stack<int> st;
	Tarjan()
	{
		tot = cnt = 0;
		memset(dfn, 0, sizeof(dfn));
		memset(col, 0, sizeof(col));
	}
	void clear(int n)
	{
		tot = cnt = 0;
		for (int i = 1; i <= n; i++)
		{
			v[i].clear();
			dfn[i] = col[i] = 0;
		}
	}
	void tarjan(int x)
	{
		dfn[x] = low[x] = ++tot;
		st.push(x);
		for (auto i : v[x])
		{
			if (!dfn[i])
			{
				tarjan(i);
				low[x] = min(low[x], low[i]);
			}
			else if (!col[i]) low[x] = min(low[x], dfn[i]);
		}
		if (dfn[x] == low[x])
		{
			cnt++;
			while (st.top() != x)
			{
				col[st.top()] = cnt;
				st.pop();
			}
			col[st.top()] = cnt;
			st.pop();
		}
	}
};
struct Dinic
{
	int n, s, t, tot, head[N], now[N];
	ll dis[N];
	struct Edge
	{
		int to, next;
		ll w;
	} e[M << 1];
	Dinic()
	{
		n = 0, tot = 1;
		memset(head, 0, sizeof(head));
	}
	void clear()
	{
		for (int i = 1; i <= n; i++) head[i] = 0;
		n = 0, tot = 1;
	}
	void addedge(int u, int v, ll w = 1)
	{
		e[++tot] = (Edge){v, head[u], w};
		head[u] = tot;
		e[++tot] = (Edge){u, head[v], 0};
		head[v] = tot;
	}
	bool bfs()
	{
		for (int i = 1; i <= n; i++) dis[i] = inf, now[i] = head[i];
		dis[s] = 0;
		queue<int> q;
		q.push(s);
		while (!q.empty())
		{
			int x = q.front();
			q.pop();
			for (int i = head[x]; i; i = e[i].next)
			{
				int y = e[i].to;
				if (dis[y] <= dis[x] + 1 || e[i].w == 0) continue;
				dis[y] = dis[x] + 1;
				q.push(y);
			}
		}
		return dis[t] != inf;
	}
	ll dfs(int x, ll sum)
	{
		if (x == t) return sum;
		ll res = 0;
		for (int &i = now[x]; i; i = e[i].next)
		{
			int y = e[i].to;
			if (dis[y] != dis[x] + 1 || e[i].w == 0) continue;
			ll k = dfs(y, min(sum, e[i].w));
			e[i].w -= k, e[i ^ 1].w += k;
			sum -= k, res += k;
			if (sum == 0) break;
		}
		return res;
	}
	ll dinic()
	{
		ll res = 0;
		while (bfs()) res += dfs(s, inf);
		return res;
	}
};
struct Primal_Dual
{
	int n, s, t, tot, head[N], now[N];
	ll h[N], dis[N];
	bool vis[N];
	struct Edge
	{
		int to, next;
		ll w, c;
	} e[M << 1];
	Primal_Dual()
	{
		n = 0, tot = 1;
		memset(head, 0, sizeof(head));
		memset(h, 0, sizeof(h));
		memset(vis, false, sizeof(vis));
	}
	void clear()
	{
		for (int i = 1; i <= n; i++) head[i] = h[i] = 0;
		n = 0, tot = 1;
	}
	void addedge(int u, int v, ll w = 1, ll c = 0)
	{
		e[++tot] = {v, head[u], w, c};
		head[u] = tot;
		e[++tot] = {u, head[v], 0, -c};
		head[v] = tot;
	}
	void spfa()
	{
		for (int i = 1; i <= n; i++) dis[i] = inf;
		dis[s] = 0;
		queue<int> q;
		q.push(s);
		while (!q.empty())
		{
			int x = q.front();
			q.pop();
			vis[x] = false;
			for (int i = head[x]; i; i = e[i].next)
			{
				int y = e[i].to;
				if (dis[y] <= dis[x] + e[i].c || e[i].w == 0) continue;
				dis[y] = dis[x] + e[i].c;
				if (vis[y]) continue;
				vis[y] = true;
				q.push(y);
			}
		}
	}
	bool dijkstra()
	{
		for (int i = 1; i <= n; i++)
		{
			if (dis[i] != inf) h[i] += dis[i];
			dis[i] = inf, now[i] = head[i];
		}
		dis[s] = 0;
		priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
		q.push({dis[s], s});
		while (!q.empty())
		{
			auto [d, x] = q.top();
			q.pop();
			if (dis[x] != d) continue;
			for (int i = head[x]; i; i = e[i].next)
			{
				int y = e[i].to;
				ll nc = e[i].c + h[x] - h[y];
				if (dis[y] <= dis[x] + nc || e[i].w == 0) continue;
				dis[y] = dis[x] + nc;
				q.push({dis[y], y});
			}
		}
		return dis[t] != inf;
	}
	ll ret;
	ll dfs(int x, ll sum)
	{
		if (x == t) return sum;
		vis[x] = true;
		ll res = 0;
		for (int &i = now[x]; i; i = e[i].next)
		{
			int y = e[i].to;
			ll nc = e[i].c + h[x] - h[y];
			if (dis[y] != dis[x] + nc || e[i].w == 0 || vis[y]) continue;
			ll k = dfs(y, min(sum, e[i].w));
			e[i].w -= k, e[i ^ 1].w += k;
			sum -= k, res += k, ret += k * e[i].c;
			if (sum == 0) break;
		}
		vis[x] = false;
		return res;
	}
	pair<ll, ll> mcmf()
	{
		spfa();
		ll res = 0;
		ret = 0;
		while (dijkstra()) res += dfs(s, inf);
		return {res, ret};
	}
};
struct Frac
{
	int x, y;
	Frac(int x = 0, int y = 1) : x(x), y(y) {}
	Frac calc()
	{
		int g = __gcd(x, y);
		x /= g, y /= g;
		if (y < 0) x = -x, y = -y;
		return {x, y};
	}
	Frac operator - ()
	{
		return {-x, y};
	}
	friend Frac operator + (Frac a, Frac b)
	{
		a.x *= b.y, b.x *= a.y;
		a.x += b.x, a.y *= b.y;
		return a.calc();
	}
	friend Frac& operator += (Frac &a, Frac b) { return a = a + b; }
	friend Frac operator - (Frac a, Frac b)
	{
		a.x *= b.y, b.x *= a.y;
		a.x -= b.x, a.y *= b.y;
		return a.calc();
	}
	friend Frac& operator -= (Frac &a, Frac b) { return a = a - b; }
	friend Frac operator * (Frac a, Frac b)
	{
		a.x *= b.x, a.y *= b.y;
		return a.calc();
	}
	friend Frac& operator *= (Frac &a, Frac b) { return a = a * b; }
	friend Frac operator / (Frac a, Frac b)
	{
		a.x *= b.y, a.y *= b.x;
		return a.calc();
	}
	friend Frac& operator /= (Frac &a, Frac b) { return a = a / b; }
};
namespace Matrix
{
	struct Matrix
	{
		ll a[K][K];
		Matrix() { memset(a, 0, sizeof(a)); }
		friend Matrix operator * (const Matrix &x, const Matrix &y)
		{
			Matrix z;
			for (int i = 0; i < K; i++) for (int j = 0; j < K; j++) if (x.a[i][j] != 0) for (int k = 0; k < K; k++) if (y.a[j][k] != 0) z.a[i][k] = (z.a[i][k] + x.a[i][j] * y.a[j][k]) % mod;
			return z;
		}
	};
	Matrix ksm(Matrix a, int b)
	{
		Matrix t;
		for (int i = 0; i < K; i++) t.a[i][i] = 1;
		while (b > 0)
		{
			if (b & 1) t = t * a;
			a = a * a, b >>= 1;
		}
		return t;
	}
	ll det(Matrix x, int n)
	{
		ll ans = 1;
		for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++)
		{
			while (x.a[i][i] != 0)
			{
				ll t = x.a[j][i] / x.a[i][i];
				for (int k = i; k <= n; k++)
				{
					x.a[j][k] -= t * x.a[i][k] % mod;
					if (x.a[j][k] < 0) x.a[j][k] += mod;
				}
				swap(x.a[i], x.a[j]);
				ans = mod - ans;
			}
			swap(x.a[i], x.a[j]);
			ans = mod - ans;
		}
		for (int i = 1; i <= n; i++) ans = ans * x.a[i][i] % mod;
		return ans;
	}
	int rnk(Matrix x, int n, int m)
	{
		int r = 0;
		for (int i = 1; i <= m && r < n; i++)
		{
			int pos = -1;
			for (int j = r + 1; j <= n; j++) if (x.a[j][i] != 0)
			{
				pos = j;
				break;
			}
			if (pos == -1) continue;
			r++;
			swap(x.a[r], x.a[pos]);
			ll w = inv(x.a[r][i]);
			for (int j = i + 1; j <= m; j++) x.a[r][j] = x.a[r][j] * w % mod;
			x.a[r][i] = 1;
			for (int j = 1; j <= n; j++) if (j != r && x.a[j][i] != 0)
			{
				for (int k = i + 1; k <= m; k++)
				{
					x.a[j][k] -= x.a[j][i] * x.a[r][k] % mod;
					if (x.a[j][k] < 0) x.a[j][k] += mod;
				}
				x.a[j][i] = 0;
			}
		}
		return r;
	}
}
namespace Poly
{
	const int gen = 3, invg = inv(gen);
	using poly = vector<ll>;
	poly& operator += (poly &f, const poly &g)
	{
		if (f.size() < g.size()) f.resize(g.size());
		for (int i = 0; i < g.size(); i++)
		{
			f[i] += g[i];
			if (f[i] >= mod) f[i] -= mod;
		}
		return f;
	}
	poly operator + (poly f, const poly &g)
	{
		f += g;
		return f;
	}
	poly& operator -= (poly &f, const poly &g)
	{
		if (f.size() < g.size()) f.resize(g.size());
		for (int i = 0; i < g.size(); i++)
		{
			f[i] -= g[i];
			if (f[i] < 0) f[i] += mod;
		}
		return f;
	}
	poly operator - (poly f, const poly &g)
	{
		f -= g;
		return f;
	}
	poly operator * (ll w, poly f)
	{
		for (int i = 0; i < f.size(); i++) f[i] = f[i] * w % mod;
		return f;
	}
	poly operator * (poly f, ll w)
	{
		for (int i = 0; i < f.size(); i++) f[i] = f[i] * w % mod;
		return f;
	}
	poly& operator *= (poly &f, ll w)
	{
		for (int i = 0; i < f.size(); i++) f[i] = f[i] * w % mod;
		return f;
	}
	void bit_reverse(poly &a, int n)
	{
		vi rev(n);
		for (int i = 0; i < n; i++)
		{
			rev[i] = (rev[i >> 1] >> 1) | ((i & 1) * (n >> 1));
			if (i < rev[i]) swap(a[i], a[rev[i]]);
		}
	}
	void ntt(poly &a, int n, int t)
	{
		a.resize(n);
		bit_reverse(a, n);
		for (int i = 1; i < n; i <<= 1)
		{
			ll wn = ksm((t == 1 ? gen : invg), (mod - 1) / (i << 1));
			vector<ll> w(i);
			w[0] = 1;
			for (int j = 1; j < i; j++) w[j] = w[j - 1] * wn % mod;
			if (i == (1 << 9) || i == (1 << 18)) for (int j = 0; j < n; j++) a[j] %= mod;
			for (int j = 0; j < n; j += i << 1) for (int k = 0; k < i; k++)
			{
				ll x = a[j + k], y = w[k] * a[j + k + i] % mod;
				a[j + k] = x + y, a[j + k + i] = x - y;
			}
		}
		if (t == 1)
		{
			for (int i = 0; i < n; i++)
			{
				a[i] %= mod;
				if (a[i] < 0) a[i] += mod;
			}
		}
		else
		{
			ll w = inv(n);
			for (int i = 0; i < n; i++) a[i] = (a[i] % mod + mod) * w % mod;
		}
	}
	poly operator * (poly f, poly g)
	{
		if (f.empty() || g.empty()) return {};
		int n = f.size() + g.size() - 1, m = 1 << __lg((n << 1) - 1);
		if (1ll * f.size() * g.size() <= 50 * m)
		{
			poly h(n);
			for (int i = 0; i < f.size(); i++) for (int j = 0; j < g.size(); j++) h[i + j] = (h[i + j] + f[i] * g[j]) % mod;
			return h;
		}
		ntt(f, m, 1);
		ntt(g, m, 1);
		for (int i = 0; i < m; i++) f[i] = f[i] * g[i] % mod;
		ntt(f, m, -1);
		f.resize(n);
		return f;
	}
	poly& operator *= (poly &f, poly g) { return f = f * move(g); }
	poly Inv(poly f, int n)
	{
		if (n == 0) return {};
		int m = 1 << __lg((n << 1) - 1);
		f.resize(m);
		poly g(m);
		g[0] = inv(f[0]);
		for (int len = 2; len <= m; len <<= 1)
		{
			poly x(len), y(len);
			for (int i = 0; i < len; i++) x[i] = f[i];
			for (int i = 0; i < (len >> 1); i++) y[i] = g[i];
			ntt(x, len, 1);
			ntt(y, len, 1);
			for (int i = 0; i < len; i++) x[i] = x[i] * y[i] % mod;
			ntt(x, len, -1);
			for (int i = 0; i < (len >> 1); i++) x[i] = 0;
			ntt(x, len, 1);
			for (int i = 0; i < len; i++) x[i] = x[i] * y[i] % mod;
			ntt(x, len, -1);
			for (int i = (len >> 1); i < len; i++) g[i] = sub(0, x[i]);
		}
		g.resize(n);
		return g;
	}
	pair<poly, poly> Div(poly f, poly g)
	{
		while (!f.empty() && f.back() == 0) f.pop_back();
		while (!g.empty() && g.back() == 0) g.pop_back();
		if (g.empty() || f.size() < g.size()) return {{}, f};
		int n = f.size() - g.size() + 1;
		poly x = f, y = g;
		reverse(x.begin(), x.end());
		reverse(y.begin(), y.end());
		x.resize(n), y.resize(n);
		x *= Inv(y, n);
		x.resize(n);
		reverse(x.begin(), x.end());
		y = f - x * g;
		y.resize(g.size());
		return {x, y};
	}
	poly operator / (poly f, poly g) { return Div(move(f), move(g)).fi; }
	poly& operator /= (poly &f, poly g) { return f = f / move(g); }
	poly operator % (poly f, poly g) { return Div(move(f), move(g)).se; }
	poly& operator %= (poly &f, poly g) { return f = f % move(g); }
	poly operator << (const poly &f, int k)
	{
		poly g(f.size() + k);
		for (int i = 0; i < f.size(); i++) g[i + k] = f[i];
		return g;
	}
	poly& operator <<= (poly &f, int k) { return f = f << k; }
	poly operator >> (const poly &f, int k)
	{
		if (f.size() <= k) return {};
		poly g(f.size() - k);
		for (int i = 0; i < g.size(); i++) g[i] = f[i + k];
		return g;
	}
	poly& operator >>= (poly &f, int k) { return f = f >> k; }
	poly Deriv(const poly &f)
	{
		if (f.size() <= 1) return {};
		poly g(f.size() - 1);
		for (int i = 1; i < f.size(); i++) g[i - 1] = f[i] * i % mod;
		return g;
	}
	poly Integr(const poly &f)
	{
		poly g(f.size() + 1);
		for (int i = 1; i < g.size(); i++) g[i] = f[i - 1] * inv_fast(i) % mod;
		return g;
	}
	poly Ln(poly f, int n)
	{
		if (n == 0) return {};
		f.resize(n);
		poly g = Deriv(f) * Inv(f, n - 1);
		g.resize(n - 1);
		return Integr(g);
	}
	poly Exp(poly f, int n)
	{
		if (n == 0) return {};
		int m = 1 << __lg((n << 1) - 1);
		f.resize(m);
		for (int i = 1; i < m; i++) f[i] = f[i] * i % mod;
		poly F(m << 1);
		for (int len = 1; len <= m; len <<= 1)
		{
			poly x(len);
			for (int i = 0; i < len; i++) x[i] = f[i];
			ntt(x, len, 1);
			for (int i = 0; i < len; i++) F[i + len] = x[i];
		}
		poly g(n);
		g[0] = 1;
		auto solve = [&](auto &self, int l, int r)
		{
			if (l == r)
			{
				if (l > 0) g[l] = g[l] * inv_fast(l) % mod;
				return;
			}
			if (r - l + 1 <= 128)
			{
				int mid = l + r >> 1;
				self(self, l, mid);
				for (int i = l; i <= mid; i++) for (int j = mid + 1; j <= r; j++) g[j] = (g[j] + g[i] * f[j - i]) % mod;
				self(self, mid + 1, r);
				return;
			}
			int len = 1 << __lg((r - l + 1 << 1) - 1), mid = l + (len >> 1) - 1;
			self(self, l, mid);
			poly x(len);
			for (int i = l; i <= mid; i++) x[i - l] = g[i]; 
			ntt(x, len, 1);
			for (int i = 0; i < len; i++) x[i] = x[i] * F[i + len] % mod;
			ntt(x, len, -1);
			for (int i = mid + 1; i <= r; i++)
			{
				g[i] += x[i - l];
				if (g[i] >= mod) g[i] -= mod;
			}
			self(self, mid + 1, r);
		};
		solve(solve, 0, n - 1);
		return g;
	}
	poly Pow(const poly &f, int n, int k)
	{
		if (n == 0) return {};
		if (k == 0) return poly(n) + poly{1};
		int p = 0;
		while (p < f.size() && f[p] == 0) p++;
		if (p == f.size() || p > (n - 1) / k) return poly(n);
		return Exp(k * Ln((f >> p) * inv(f[p]), n - k * p), n - k * p) * ksm(f[p], k) << k * p;
	}
	poly Sqrt(poly f, int n)
	{
		if (n == 0) return {};
		int m = 1 << __lg((n << 1) - 1);
		f.resize(m);
		poly g(m);
		g[0] = 1;
		for (int len = 2; len <= m; len <<= 1)
		{
			poly x(len), y(len);
			for (int i = 0; i < len; i++) x[i] = f[i], y[i] = g[i];
			x *= Inv(y, len);
			for (int i = (len >> 1); i < len; i++) g[i] = (x[i] & 1 ? x[i] + mod : x[i]) >> 1;
		}
		g.resize(n);
		return g;
	}
	ll Eval(const poly &f, ll x)
	{
		ll ans = 0;
		for (int i = f.size() - 1; i >= 0; i--) ans = (ans * x + f[i]) % mod;
		return ans;
	}
	poly Interp(const vector<ll> &x, const vector<ll> &y)
	{
		int n = x.size();
		poly f(n + 1), g(n);
		f[0] = 1;
		for (int i = 0; i < n; i++) for (int j = i; j >= 0; j--)
		{
			f[j + 1] += f[j];
			if (f[j + 1] >= mod) f[j + 1] -= mod;
			f[j] = f[j] * (mod - x[i]) % mod;
		}
		for (int i = 0; i < n; i++)
		{
			ll t = 1, k = f[n];
			for (int j = 0; j < n; j++) if (j != i) t = t * (x[i] - x[j] + mod) % mod;
			t = y[i] * inv(t) % mod;
			for (int j = n - 1; j >= 0; j--)
			{
				g[j] = (g[j] + k * t) % mod;
				k = (f[j] + k * x[i]) % mod;
			}
		}
		return g;
	}
}
namespace FWT
{
	void OR(ll a[], int n, int t)
	{
		for (int i = 1; i < n; i <<= 1) for (int j = 0; j < n; j += i << 1) for (int k = 0; k < i; k++) a[j + k + i] += t * a[j + k];
		for (int i = 0; i < n; i++)
		{
			a[i] %= mod;
			if (a[i] < 0) a[i] += mod;
		}
	}
	void AND(ll a[], int n, int t)
	{
		for (int i = 1; i < n; i <<= 1) for (int j = 0; j < n; j += i << 1) for (int k = 0; k < i; k++) a[j + k] += t * a[j + k + i];
		for (int i = 0; i < n; i++)
		{
			a[i] %= mod;
			if (a[i] < 0) a[i] += mod;
		}
	}
	void XOR(ll a[], int n, int t)
	{
		for (int i = 1; i < n; i <<= 1) for (int j = 0; j < n; j += i << 1) for (int k = 0; k < i; k++)
		{
			ll x = a[j + k], y = a[j + k + i];
			a[j + k] = x + y, a[j + k + i] = x - y;
		}
		if (t == 1)
		{
			for (int i = 0; i < n; i++)
			{
				a[i] %= mod;
				if (a[i] < 0) a[i] += mod;
			}
		}
		else
		{
			ll w = inv(n);
			for (int i = 0; i < n; i++)
			{
				a[i] = a[i] % mod * w % mod;
				if (a[i] < 0) a[i] += mod;
			}
		}
	}
}
string s;
vi vec;
void updl(int x, int y)
{
	vec.pb(min(x, y));
	s[x] ^= 1, s[y] ^= 1;
}
void updr(int x, int y)
{
	vec.pb(max(x, y));
	s[x] ^= 1, s[y] ^= 1;
}
void upd(int x, int y, int z)
{
	int p = x ^ y ^ z ^ min({x, y, z}) ^ max({x, y, z});
	vec.pb(p);
	s[x] ^= 1, s[y] ^= 1, s[z] ^= 1;
}
void solve()
{
	int n;
	cin >> n >> s;
	s = " " + s + " ";
	int p = -1;
	for (int i = 2; i < n; i++) if (s[i] == s[i - 1] && s[i] == s[i + 1])
	{
		p = i;
		break;
	}
	if (p == -1 && s[1] != s[2] && s[n - 1] != s[n])
	{
		cout << -1 << '\n';
		return;
	}
	vec.clear();
	int l = -1, r = -1;
	if (p != -1)
	{
		if (s[p] == '1') upd(p - 1, p, p + 1);
		l = p - 1, r = p + 1;
		while (true)
		{
			while (s[l - 1] == '0') l--;
			while (s[r + 1] == '0') r++;
			if (l == 1 || r == n) break;
			int cl = 1, cr = 1;
			while (cl < 3 && s[l - cl - 1] == '1') cl++;
			while (cr < 3 && s[r + cr + 1] == '1') cr++;
			if (cl == 3)
			{
				upd(l - 1, l - 2, l - 3);
				continue;
			}
			if (cr == 3)
			{
				upd(r + 1, r + 2, r + 3);
				continue;
			}
			if (cl == 2)
			{
				upd(l, r - 1, r);
				upd(l, l - 1, l - 2);
				upd(r - 1, r, r + 1);
				continue;
			}
			if (cr == 2)
			{
				upd(l, l + 1, r);
				upd(r, r + 1, r + 2);
				upd(l + 1, l, l - 1);
				continue;
			}
			if (r + 1 < n)
			{
				upd(l, r - 1, r);
				upd(r - 1, r, r + 1);
				l++;
			}
			else
			{
				upd(l, l + 1, r);
				upd(l - 1, l, l + 1);
				r--;
			}
		}
	}
	if (l == 1 || (p == -1 && s[1] == s[2]))
	{
		if (s[1] == '1')
		{
			if (s[3] == '1') upd(1, 2, 3);
			else updl(1, 2);
		}
		int p = 1;
		while (true)
		{
			while (s[p + 1] == '0') p++;
			if (p == n) break;
			int c = 1;
			while (c < 3 && s[p + c + 1] == '1') c++;
			if (c == 3)
			{
				upd(p + 1, p + 2, p + 3);
				continue;
			}
			if (c == 1)
			{
				updl(p - 1, p);
				upd(p - 1, p, p + 1);
				continue;
			}
			if (p == 2)
			{
				updl(1, 2);
				updl(3, 4);
				updl(1, 2);
			}
			else
			{
				upd(1, 2, p);
				updl(1, 2);
				upd(p, p + 1, p + 2);
			}
		}
	}
	else
	{
		if (s[n] == '1')
		{
			if (s[n - 2] == '1') upd(n, n - 1, n - 2);
			else updr(n, n - 1);
		}
		int p = n;
		while (true)
		{
			while (s[p - 1] == '0') p--;
			if (p == 1) break;
			int c = 1;
			while (c < 3 && s[p - c - 1] == '1') c++;
			if (c == 3)
			{
				upd(p - 1, p - 2, p - 3);
				continue;
			}
			if (c == 1)
			{
				updr(p, p + 1);
				upd(p - 1, p, p + 1);
				continue;
			}
			if (p == n - 1)
			{
				updr(n, n - 1);
				updr(n - 2, n - 3);
				updr(n, n - 1);
			}
			else
			{
				upd(n, n - 1, p);
				updr(n, n - 1);
				upd(p, p - 1, p - 2);
			}
		}
	}
	reverse(vec.begin(), vec.end());
	cout << vec.size() << '\n';
	for (auto i : vec) cout << i << " ";
	cout << '\n';
}
bool Med;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cerr << abs(&Mbe - &Med) / 1048576.0 << "MB" << endl;
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}