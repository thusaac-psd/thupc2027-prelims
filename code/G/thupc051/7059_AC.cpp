#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fin(x) freopen(#x ".in", "r", stdin);
#define fout(x) freopen(#x ".out", "w", stdout);
#define file(x) fin(x) fout(x)
constexpr int N = 3e5 + 5;
int n, m, s, p, fa[N], ans;
bitset <N> visS, visT;
vector <int> e1[N], e2[N];
vector <pair <int, pair <int, int> > > E;
queue <int> q;
int getfa(int x) { return x == fa[x] ? x : fa[x] = getfa(fa[x]); }
int merge(int x, int y) {
	x = getfa(x), y = getfa(y);
	if (x == y) return 1;
	fa[x] = y;
	return 0;
}
signed main() {
	cin.tie(0) -> sync_with_stdio(false); 
	cin >> n >> m, ++n;
	for (int i = 1; i <= n; ++i) fa[i] = i;
	for (int i = 1, x, y, z; i <= m; ++i) {
		cin >> x >> y >> z, E.push_back({-z, {x, y}});
		e1[x].push_back(y), e2[y].push_back(x);
	}
	cin >> s >> p;
	for (int i = 1, x; i <= p; ++i) {
		cin >> x, fa[x] = n;
		e1[x].push_back(n), e2[n].push_back(x);
	}
	q.push(s);
	while(q.size()) {
		int x = q.front(); q.pop();
		if (visS[x]) continue;
		visS[x] = true;
		for (int y : e1[x]) q.push(y);
	}
	q.push(n);
	while(q.size()) {
		int x = q.front(); q.pop();
		if(visT[x]) continue;
		visT[x] = true;
		for (int y : e2[x]) q.push(y);
	}
	sort(E.begin(), E.end());
	for (auto i : E) {
		int x = i.second.first, y = i.second.second, z = -i.first;
		if (!visS[x] || !visS[y] || !visT[x] || !visT[y]) continue;
		ans += z * merge(x, y);
	}
	cout << ans;
}