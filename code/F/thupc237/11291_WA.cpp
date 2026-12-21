#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e5 + 5, M = 3000;
int n, a[N], p[N], q[N], c[N], A, B, f[M], gx[M], gy[M], oi[M], oj[M], on;
int om, ot[N], oa[N], ob[N], oc[N];
vector<int> ps[M];
int id(int i, int j) { return i * 40 + j; }
struct T { int t, i, j, k; } ;
int opt = 0;
bool dfs(int k) {
	if(k == on) return 1;
	if(opt > 100000) return 0;
	opt ++;
	int i = oi[k], j = oj[k], u = id(i, j), w = f[u];
	if(!w) return dfs(k + 1);
	if(!i && !j) return w == 1 ? dfs(k + 1) : 0;
	if(!j) {
		if(w & 1) return 0;
		int x = w / 2;
		f[id(i - 1, j)] += x;
		if(dfs(k + 1)) { gx[u] = x, gy[u] = 0; return 1; }
		f[id(i - 1, j)] -= x;
		return 0;
	}
	if(!i) {
		if(w % 3) return 0;
		int y = w / 3;
		f[id(i, j - 1)] += y;
		if(dfs(k + 1)) { gx[u] = 0, gy[u] = y; return 1; }
		f[id(i, j - 1)] -= y;
		return 0;
	} 
	int r = w & 1, t = w / 3;
	if(r > t) return 0;
	int T0 = f[id(i, j - 1)], B0 = f[id(i - 1, j)];
	int ys[3], m = 0;
	for (int d = 0; d < 3; d++) { int y = r + 2 * d; if(y <= t) ys[m ++] = y; }
	for (int b = 0; b < 2; b++) {
		for (int q = 0; q < m; q++) {
			int y = ys[q];
			if(T0 + y == 1) continue;
			int x = (w - 3 * y) / 2;
			int fl = (B0 + x == 1);
			if((b == 0) != (fl == 0)) continue;
			f[id(i - 1, j)] += x, f[id(i, j - 1)] += y;
			if(dfs(k + 1)) { gx[u] = x, gy[u] = y; return 1; }
			f[id(i - 1, j)] -= x, f[id(i, j - 1)] -= y;
		}
	}
	return 0;
}
void solve() {
	opt = 0;
	cin >> n; int S = 0;
	for (int i = 1; i <= n; i++) cin >> a[i], S += a[i];
	for (int i = 0; i < M; i++) f[i] = gx[i] = gy[i] = 0, ps[i].clear();
	on = om = 0;
	for (int i = 1; i <= n; i++) {
		int v = a[i], x = 0, y = 0;
		while(v % 2 == 0) v /= 2, x ++;
		while(v % 3 == 0) v /= 3, y ++;
		c[i] = v, p[i] = x, q[i] = y;
	}
	for (int i = 2; i <= n; i++) if(c[i] != c[1]) { cout << "No\n"; return; }
	if(S % c[1]) { cout << "No\n"; return; }
	int T = S / c[1], t = T; A = B = 0;
	while(t % 2 == 0) t /= 2, A ++;
	while(t % 3 == 0) t /= 3, B ++;
	if(t != 1) { cout << "No\n"; return; }
	for (int i = 1; i <= n; i++)
		if(p[i] > A || q[i] > B) {
			cout << "No\n";
			return;
		}
	for (int i = 1; i <= n; i++) f[id(A - p[i], B - q[i])] ++;
	for (int s = A + B; s >= 0; s --) for (int i = min(A, s); i >= max(0ll, s - B); i --)
		oi[on] = i, oj[on] = s - i, on ++;
	if(!dfs(0)) { cout << "No\n"; return; }
	for (int i = 1; i <= n; i++) ps[id(p[i], q[i])].push_back(i);
	for (int s = 0; s <= A + B; s ++) {
		for (int x = max(0ll, s - B); x <= min(A, s); x ++) {
			int y = s - x, i = A - x, j = B - y, u = id(i, j);
			int cx = gx[u], cy = gy[u];
			if(!cx && !cy) continue;
			vector<int> &V = ps[id(x, y)];
			sort(V.begin(), V.end());
			int h = 0;
			for (int k = 0; k < cy; k++) {
				ot[om] = 3, oa[om] = V[h], ob[om] = V[h + 1], oc[om] = V[h + 2], om ++;
				ps[id(x, y + 1)].push_back(V[h]), h += 3;
			}
			for (int k = 0; k < cx; k++) {
				ot[om] = 2, oa[om] = V[h], ob[om] = V[h + 1], oc[om] = 0, om ++;
				ps[id(x + 1, y)].push_back(V[h]), h += 2;
			}
			V.clear();
		}
	} 
	cout << "Yes\n";
	cout << om << '\n';
	for (int i = 0; i < om; i++) {
		if(ot[i] == 2) cout << "2 " << oa[i] << ' ' << ob[i] << '\n';
		else cout << "3 " << oa[i] << ' ' << ob[i] << ' ' << oc[i] << '\n';
	}
} 
signed main() {
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	int TT; cin >> TT;
	while(TT --) solve();
	return 0;
}