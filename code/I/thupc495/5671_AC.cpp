#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
#define pii pair<int, int>
#define ppc __builtin_popcountll
#define ctz __builtin_ctzll
#define ld double

inline int read() {
	char c = getchar();
	int a = 0, b = 1;
	while(c < '0' || c > '9') b = ((c == '-') ? -1 : b), c = getchar();
	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
	return a * b;
}

pii a[3], b[3], A[3], B[3];

bool getLine() {
	for (int i = 0; i < 3; i ++) {
		bool flg = false; int ni = (i + 1) % 3;
		long long px = a[i].first - a[ni].first;
		long long py = a[i].second - a[ni].second;
		for (int j = 0; j < 3; j ++) {
			int nj = (j + 1) % 3;
			long long qx = b[j].first - b[nj].first;
			long long qy = b[j].second - b[nj].second;
			if (px == qx && py == qy) flg = 1;
			if (px == -qx && py == -qy) flg = 1;
		}
		if (!flg) return false;
	}
	return true;
}
pii xx(pii x, pii y) {
	return {x.fi - y.fi, x.se - y.se};
}
pii folder(pii x, pii y, pii z) {
	return (pii) {y.first + z.first - x.first, y.second + z.second - x.second};
}
bool pppppp(pii ab, pii cd, pii ef) {
//	printf("(%lld, %lld)\n", ef.first, ef.second);
	if (1ll * ab.first * cd.second == 1ll * ab.second * cd.first) {
		if (1ll * ab.second * ef.first != 1ll * ab.first * ef.second) {
			return false;
		}
		if (1ll * ab.second * ef.first == 0) return true;
		return __gcd(1ll * ab.first * ab.second, 1ll * ab.second * cd.first) == 1ll * ab.second * ef.first;
	}
	if ((1ll * ab.second * ef.first - 1ll * ab.first * ef.second) % (1ll * ab.first * cd.second - 1ll * ab.second * cd.first) != 0)
		return false;
	if ((1ll * cd.second * ef.first - 1ll * cd.first * ef.second) % (1ll * ab.first * cd.second - 1ll * ab.second * cd.first) != 0)
		return false;
	return true;
}
void solve() {
	for (int i = 0; i  < 3; i ++)
		a[i].first = read(), a[i].second = read();
	for (int i = 0; i < 3; i ++)
		b[i].first = read(), b[i].second = read();
	if (!getLine()) {
		cout << "No\n";
		return ;
	}
	pii ap, bp, app, bpp;
	ap = folder(a[0], a[1], a[2]);
	bp = folder(a[1], a[0], a[2]);
	app = folder(a[0], bp, a[2]);
	bpp = folder(a[1], ap, a[2]);
	if (!pppppp(xx(a[0], ap), xx(a[0], app), xx(a[0], b[0]))) {
		cout << "No\n";
		return ;
	}
	if (!pppppp(xx(a[1], bp), xx(a[1], bpp), xx(a[1], b[1]))) {
		cout << "No\n";
		return ;
	}
	cout << "Yes\n";
}

signed main() {
	int qwq = read();
	while (qwq --)
		solve();
	return 0;
}