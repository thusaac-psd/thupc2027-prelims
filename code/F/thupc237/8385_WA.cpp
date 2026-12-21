#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e5 + 5, M = 3005;
int t, n, sum, c, x, y, m, nv, rt, now;
int u[N], cnt[M], val[M], a[M], b[M], id[M], pw2[114], pw3[514];
struct T { int t, i, j, k; } ;
vector<int> g[M];
vector<T> ans; 
int F(int x) {
	return pw2[x / m] * pw3[x % m];
}
bool cmp(int i, int j) { return F(i) > F(j); }
void solve() {
	cin >> n; sum = 0;
	for (int i = 1; i <= n; i++) cin >> u[i], sum += u[i];
	c = -1; bool flag = 0;
	for (int i = 1; i <= n; i++) {
		int z = u[i];
		while(z % 2ll == 0) z /= 2ll;
		while(z % 3ll == 0) z /= 3ll;
		if(c == -1) c = z;
		else if(c != z) flag = 1;
	}
	if(flag || sum % c != 0) {
		cout << "No\n";
		return;
	}
	t = sum / c, now = t;
	x = y = 0;
	while(now % 2ll == 0) now /= 2ll, x ++;
	while(now % 3ll == 0) now /= 3ll, y ++;
	if(now != 1) { cout << "No\n"; return; }
	m = y + 1, nv = (x + 1) * (y + 1);
	pw2[0] = 1;
	for (int i = 1; i <= x; i++) pw2[i] = pw2[i - 1] * 2ll;
	pw3[0] = 1;
	for (int i = 1; i <= y; i++) pw3[i] = pw3[i - 1] * 3ll;
	for (int i = 0; i < nv; i++) g[i].clear(), cnt[i] = val[i] = a[i] = b[i] = 0;
	flag = 0;
	for (int i = 1; i <= n; i++) {
		int z = u[i] / c, p = 0, q = 0;
		while(z % 2ll == 0) p ++, z /= 2ll;
		while(z % 3ll == 0) q ++, z /= 3ll;
		if(z != 1ll || p > x || q > y) {
			flag = 1;
			break;
		} 
		int id = p * m + q;
		cnt[id] ++, g[id].push_back(i);
	}
	if(flag) { cout << "No\n"; return; }
	for (int i = 0; i < nv; i++) id[i] = i;
	sort(id, id + nv, cmp);
	rt = x * m + y, val[rt] = 1;
	bool ok = 1;
	for (int ot = 0; ot < nv; ot++) {
		int i = id[ot], p = i / m, q = i % m;
		int r = val[i] - cnt[i];
		if(r < 0) { ok = 0; break; }
		if(!r) continue;
		if(!p && !q) { ok = 0; break; }
		if(!p) {
			int id3 = p * m + (q - 1);
			a[i] = 0, b[i] = r, val[id3] += 3 * r;
		} else if(!q) {
			int id2 = (p - 1) * m + q;
			a[i] = r, b[i] = 0;
			if(val[id2] + 2 * r < cnt[id2]) {
				ok = 0;
				break;
			}
			val[id2] += 2 * r;
		} else {
			int id2 = (p - 1) * m + q, aa = 0;
			if(val[id2] < cnt[id2]) {
				int d = cnt[id2] - val[id2];
				aa = (d + 1) / 2ll;
			}
			if(aa > r) { ok = 0; break; }
			int bb = r - aa, id3 = p * m + (q - 1);
			val[id2] += 2ll * aa, val[id3] += 3ll * bb;
			a[i] = aa, b[i] = bb; 
		}
	}
	if(!ok) { cout << "No\n"; return; }
	reverse(id, id + nv); ans.clear();
	for (int ot = 0; ot < nv && ok; ot++) {
		int i = id[ot], p = i / m, q = i % m;
		if(p + 1 <= x) {
			int h = (p + 1) * m + q, s = a[h];
			for (int k = 0; k < s; k++) {
				if((int)g[i].size() < 2) { ok = 0; break; }
				int j1 = g[i].back(); g[i].pop_back();
				int j2 = g[i].back(); g[i].pop_back();
				if(j1 > j2) swap(j1, j2);
				g[h].push_back(j1);
				ans.push_back({2, j1, j2, 0});
			}
			if(!ok) break;
		}
		if(q + 1 <= y) {
			int h = p * m + q + 1, s = b[h];
			for (int k = 0; k < s; k++) {
				if((int)g[i].size() < 3) { ok = 0; break; }
				int j1 = g[i].back(); g[i].pop_back();
				int j2 = g[i].back(); g[i].pop_back();
				int j3 = g[i].back(); g[i].pop_back();
				if(j1 > j2) swap(j1, j2); if(j1 > j3) swap(j1, j3); if(j2 > j3) swap(j2, j3);
				if(j1 > j2) swap(j1, j2); if(j1 > j3) swap(j1, j3); if(j2 > j3) swap(j2, j3);
				if(j1 > j2) swap(j1, j2); if(j1 > j3) swap(j1, j3); if(j2 > j3) swap(j2, j3);
				g[h].push_back(j1);
				ans.push_back({3, j1, j2, j3});
			}
			if(!ok) break;
		}
	}
	if(!ok || (int)g[rt].size() != 1) {
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
	cout << (int)ans.size() << '\n';
	for (auto s : ans) {
		if(s.t == 2) cout << s.t << ' ' << s.i << ' ' << s.j << '\n';
		else cout << s.t << ' ' << s.i << ' ' << s.j << ' ' << s.k << '\n';
	}
} 
signed main() {
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	int TT; cin >> TT;
	while(TT --) solve();
	return 0;
}