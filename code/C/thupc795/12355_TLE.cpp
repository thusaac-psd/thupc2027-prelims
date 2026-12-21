#include<bits/stdc++.h>
using namespace std;

namespace Soyorin {
typedef long long ll;
typedef unsigned char uchar;

inline namespace MyIO {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

inline namespace Base {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())
	
	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr ll INF = 2e18;

constexpr int fn = 1e5;
constexpr int N = fn + 10;

int n, qn;
struct nde {
	ll c, t; uchar is_newest;
};
nde a[N], b[N]; int id[N];
uchar solved[N]; ll ans[N];

nde *d[N];

extern int U_l;
constexpr int B = 200;
constexpr inline int Bl(int p) { return (p - 1) * B + 1; }
constexpr inline int Br(int p) { return min(p * B, U_l); }
constexpr inline int Bk(int x) { return (x - 1) / B + 1; }

int U_l; ll U[N << 1];
nde *ord[N << 1];
void discrete() {
	for (int i = 1; i <= n; ++i) Min<ll>(a[i].c, n);
	for (int i = 1; i <= qn; ++i) Min<ll>(b[i].c, n);
	for (int i = 1; i <= n; ++i) if (a[i].t == -1) a[i].t = INF;
	for (int i = 1; i <= qn; ++i) if (b[i].t == -1) b[i].t = INF;

	U_l = 0;
	for (int i = 1; i <= n; ++i) ord[++U_l] = &a[i];
	for (int i = 1; i <= qn; ++i) ord[++U_l] = &b[i];
	sort(ord + 1, ord + U_l + 1, [&](nde *x, nde *y) -> bool { return x->t < y->t; });
	for (int i = 1; i <= U_l; ++i) {
		U[i] = ord[i]->t;
		ord[i]->t = i;
	}
	return;
}

struct Info {
	int s, w;
	Info() : s(-1), w(-1) {}
	Info(int s, int w) : s(s), w(w) {}
	friend inline Info operator + (const Info &A, const Info &B) { return Info(A.s + B.s, min(A.w, A.s + B.w)); }
	friend inline Info operator += (Info &A, const Info &B) { return A = A + B; }
	inline bool is_ok(int cnt) const {
		return cnt + w >= 0;
	}
};
inline int calc_S(int n) {
	int S = 1; for (; S < n; S <<= 1);
	return S;
}
struct SGT {
	int n; Info tr[N << 3];
	inline void pus(int x) {
		tr[x] = tr[x << 1] + tr[x << 1 | 1];
		return;
	}
	void init(int _n) {
		n = calc_S(_n + 1);
		for (int i = 0; i < n; ++i) tr[n + i] = Info();
		for (int i = _n; i < n; ++i) tr[n + i] = Info(100, 100);
		
		return;
	}
	void PUS() {
for (int x = n - 1; x >= 1; --x) pus(x);
return;
	}
	void upd(int u, int k) {
		int x = n + u; tr[x].s += k, tr[x].w += k;
		for (x >>= 1; x; x >>= 1) pus(x);
		return;
	}
	Info qry_ans() const {
		return tr[1];
	}
} sgt;

void Anonchan() {
	n = rd(), qn = rd();
	for (int i = 1; i <= n; ++i) a[i].c = rd(), a[i].t = rd();
	for (int i = 1; i <= qn; ++i) id[i] = rd(), b[i].c = rd(), b[i].t = rd();
	discrete();

	for (int p = 1; p <= Bk(U_l); ++p) {
		sgt.init(n);
		for (int i = 1; i <= n; ++i) a[i].is_newest = 1;
		for (int i = 1; i <= qn; ++i) b[i].is_newest = 0;
		for (int i = 1; i <= n; ++i) d[i] = &a[i];

		int cnt = 0;
		for (int i = 1; i <= n; ++i) {
			if (a[i].t > Br(p)) {
				int x = sgt.n + a[i].c;
				sgt.tr[x].s += +1;
				sgt.tr[x].w += +1;
			}
			else ++cnt;
		}
		sgt.PUS();
		if (!solved[0]) {
			if (sgt.qry_ans().is_ok(cnt)) {
				for (int u = Br(p); u >= Bl(p); --u) {
					if (ord[u]->is_newest) --cnt, sgt.upd(ord[u]->c, +1);
					if (!sgt.qry_ans().is_ok(cnt)) {
						solved[0] = 1;
						ans[0] = U[u];
						for (int v = u; v <= Br(p); ++v) {
							if (ord[v]->is_newest) ++cnt, sgt.upd(ord[v]->c, -1);
						}
						break;
					}
				}
				if (!solved[0]) {
					solved[0] = 1;
					ans[0] = 0;
					for (int v = Bl(p); v <= Br(p); ++v) {
							if (ord[v]->is_newest) ++cnt, sgt.upd(ord[v]->c, -1);
						}
				}
			}
		}
		for (int i = 1; i <= qn; ++i) {
			int x = id[i];

			if (d[x]->t > Br(p)) sgt.upd(d[x]->c, -1);
			else --cnt;
			d[x]->is_newest = 0;
			
			d[x] = &b[i];
			if (d[x]->t > Br(p)) sgt.upd(d[x]->c, +1);
			else ++cnt;
			d[x]->is_newest = 1;

			if (!solved[i]) {
				if (sgt.qry_ans().is_ok(cnt)) {
					for (int u = Br(p); u >= Bl(p); --u) {
						if (ord[u]->is_newest) --cnt, sgt.upd(ord[u]->c, +1);
						if (!sgt.qry_ans().is_ok(cnt)) {
							solved[i] = 1;
							ans[i] = U[u];
							for (int v = u; v <= Br(p); ++v) {
								if (ord[v]->is_newest) ++cnt, sgt.upd(ord[v]->c, -1);
							}
							break;
						}
					}
					// #warning assert
					// assert(solved[i]);
					if (!solved[i]) {
						solved[i] = 1;
						ans[i] = 0;
						for (int v = Bl(p); v <= Br(p); ++v) {
							if (ord[v]->is_newest) ++cnt, sgt.upd(ord[v]->c, -1);
						}
					}
				}
			}
		}
	}

	for (int i = 0; i <= qn; ++i) {
		// #warning assert
		// if (!solved[i]) {
		// 	cerr bug(i) bug(ans[i]) << endl;
		// }
		if (ans[i] >= INF) wrln(-1);
		else wrln(ans[i]);
	}
	return;
}
}
int main() {
	Soyorin::Anonchan();
	return 0;
}
