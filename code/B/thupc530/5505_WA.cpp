#include <bits/stdc++.h>
using namespace std;
#define filename "xxx" 

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3f
#define pii pair<int, int> 
#define all(v) v.begin(), v.end()
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)

template<class T> bool vmax(T &a, T b) { return b > a ? a = b, true : false; }
template<class T> bool vmin(T &a, T b) { return b < a ? a = b, true : false; }
template<class T> void clear(T &x) { T().swap(x); }

const int N = 150005;

constexpr int P1 = 905046139;
constexpr int P2 = 912613337;
constexpr pii B = {506519303, 598732657};
const pii operator + (const pii &a, const pii &b) {
	return {(a.first + b.first) % P1, (a.second + b.second) % P2};
}
const pii operator - (const pii &a, const pii &b) {
	return {(a.first - b.first + P1) % P1, (a.second - b.second + P2) % P2};
}
const pii operator * (const pii &a, const pii &b) {
	return {(1ll * a.first * b.first) % P1, (1ll * a.second * b.second) % P2};
}

pii pw[15000005];

int n;
struct str {
	string s;
	int len;
	vector<pii> tb;
	pii geth(int i, int j) {
		return tb[j] - tb[i - 1] * pw[j - i + 1];
	}
	void init() {
		cin >> s, len = s.size(), s = ' ' + s;
		tb.resize(len + 1);
		upw(i, 1, len) tb[i] = tb[i - 1] * B + pii(s[i], s[i]);
	}
} a[N];

int cmp(int i, int l1, int r1, int j, int l2, int r2) {
	int L = 1, R = min(r1 - l1 + 1, r2 - l2 + 1) + 1;
	while(L < R) {
		int mid = L + R >> 1;
		if(a[i].geth(l1, l1 + mid - 1) != a[j].geth(l2, l2 + mid - 1)) R = mid;
		else L = mid + 1;
	}
	if(L > min(r1 - l1 + 1, r2 - l2 + 1)) {
		return r1 - l1 + 1 < r2 - l2 + 1;
	}
	return a[i].s[l1 + L - 1] < a[j].s[l2 + L - 1];
}

int p[N];
pii pre[N], suf[N];

map<pii, pii> mp;

struct edge {
	int v, nxt; 
} e[N << 6];
int hd[N << 2], tot, etot;

void ae(int u, int v) {
	// cerr << "du " << u << ' ' << v << '\n';
	e[++etot] = {v, hd[u]}, hd[u] = etot;
}

int id[N << 2];
void bd(int p, int l, int r) {
	if(l == r) return id[p] = l, void();
	id[p] = ++tot;
	int mid = l + r >> 1;
	bd(p << 1, l, mid), bd(p << 1 | 1, mid + 1, r);
	ae(id[p], id[p << 1]), ae(id[p], id[p << 1 | 1]);
}
void update(int p, int l, int r, int ql, int qr, int x) {
	if(l == ql && r == qr) return ae(x, id[p]), void();
	int mid = l + r >> 1;
	if(mid >= qr) update(p << 1, l, mid, ql, qr, x);
	else if(mid < ql) update(p << 1 | 1, mid + 1, r, ql, qr, x);
	else update(p << 1, l, mid, ql, mid, x), update(p << 1 | 1, mid + 1, r, mid + 1, qr, x);
}


int dfn[N << 2], low[N << 2], st[N << 2], top, num, colour[N << 2], knum;
bitset<N << 2> inst;
void Tarjan(int u) {
	dfn[u] = low[u] = ++num, st[++top] = num, inst[u] = 1;
	// cerr << "meow " << u << '\n';
	for(int i = hd[u]; i; i = e[i].nxt) {
		int v = e[i].v;
		// cerr << ' ' << v << '\n';
		if(!dfn[v]) Tarjan(v), vmin(low[u], low[v]);
		else if(inst[v]) vmin(low[u], dfn[v]);
	}
	if(low[u] == dfn[u]) {
		++knum;
		while(top) {
			int x = st[top--];
			colour[x] = knum;
			inst[x] = 0;
			if(x == u) break;
		}
	}
}

int ck(int lim) {
	upw(i, 1, n) pre[i] = a[p[i]].geth(1, lim), suf[i] = a[p[i]].geth(a[p[i]].len - lim + 1, a[p[i]].len);
	clear(mp);
	{
		int last = -1;
		upw(i, 1, n) {
			if(i == 1 || pre[i] != pre[i - 1]) last = i;
			if(i == n || pre[i] != pre[i + 1]) mp[pre[i]] = {last, i};
		}
	}
	etot = 0, tot = n, knum = 0, num = 0, top = 0, knum = 0;
	upw(i, 1, n << 2) hd[i] = 0, dfn[i] = low[i] = 0, colour[i] = 0, inst[i] = 0;
	// upw(i, 1, n) cerr << pre[i].first << "    " << suf[i].first << '\n';
	// cerr << '\n';
	bd(1, 1, n);
	upw(i, 1, n) {
		if(mp.find(suf[i]) == mp.end()) return 0;
		auto [l, r] = mp[suf[i]];
		// cerr << "? " << i << ": " << l << ' ' << r << '\n';
		update(1, 1, n, l, r, i);
	}
	upw(i, 1, tot) Tarjan(i);
	// upw(i, 1, n) cerr << colour[i] << '\n';
	upw(i, 1, n) if(colour[i] != colour[1]) return 0;
	return 1;
}

void WaterM() {
	cin >> n;
	int L = 0, R = inf;
	upw(i, 1, n) a[i].init(), vmin(R, a[i].len), p[i] = i;
	// return;
	sort(p + 1, p + n + 1, [&] (int i, int j) {
		return cmp(i, 1, a[i].len, j, 1, a[j].len);
	});
	
	// cerr << ck(2) << '\n';
	// return;
	
	while(L < R) {
		int mid = L + R + 1 >> 1;
		// cerr << "meow " << L << ' ' << R << '\n';
		if(ck(mid)) L = mid;
		else R = mid - 1;
	}
	cout << L << '\n';
}

signed main() {
	// freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	signed _ = 1;
	// cin >> _;
	pw[0] = {1, 1};
	upw(i, 1, 15000000) pw[i] = pw[i - 1] * B;
	upw(round, 1, _) WaterM();
	return 0;
}


