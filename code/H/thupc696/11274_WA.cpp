#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2000050;
int T, n, m, i, j, k, x, y, a[N], b[N], c[N], s[N], ans;
vector<int> z[N];
void dfs(int k, int last) {
	int p, p2, s1 = 0, s2 = 0, s3 = 0, s4 = 0, w = 0, w2 = 0, he = 0, he2 = 0, he3 = 0;
	for (auto y : z[k]) {
		if (y == last) continue;
		dfs(y, k);
		if (a[y] > s1) s2 = s1, s1 = a[y], w = y;
		else if (a[y] > s2) s2 = a[y];
		if (b[y] > s3) s4 = s3, s3 = b[y], w2 = y;
		else if (b[y] > s4) s4 = b[y];
		he += a[y], he2 += b[y], he3 += c[y];
	}
	ans += s1+s3-he-he2;
	a[k] = s2, b[k] = s4, s[k] += s2-s4, s1 -= s2, s3 -= s4;
	if (s[k] < 0) {
		a[k] -= s[k];
		if (s1 >= -s[k]) s1 += s[k], s[k] = 0;
		else {
			s[k] += s1, s1 = 0;
			ans += -s[k], s[k] = 0;
		}
	}
	else {
		b[k] += s[k];
		if (s3 >= s[k]) s3 -= s[k], s[k] = 0;
		else {
			s[k] -= s3, s3 = 0;
			ans += s[k], s[k] = 0;
		}
	}
	if (w != w2) {
		if (s1 && w2) {
			p = min(s1, c[w2]);
			s1 -= p, c[w2] -= p, a[k] += p, b[k] += p, he3 -= p;
		}
		if (s3 && w) {
			p = min(s3, c[w]);
			s3 -= p, c[w] -= p, a[k] += p, b[k] += p, he3 -= p;
		}
	}
	p = min(s1, s3), s1 -= p, s3 -= p, a[k] += p, b[k] += p, p2 = p;
	for (auto y : z[k]) {
		if (y == last || y == w || y == w2) continue;
		if (p2) {
			p = min(p2, (c[y]-s1-s3+1)/2);
			if (p > 0) s1 += p, s3 += p, a[k] -= p, b[k] -= p;
		}
		if (s1) {
			p = min(s1, c[y]);
			s1 -= p, c[y] -= p, a[k] += p, b[k] += p, he3 -= p;
		}
		if (s3) {
			p = min(s3, c[y]);
			s3 -= p, c[y] -= p, a[k] += p, b[k] += p, he3 -= p;
		}
	}
	c[k] = s1+s3+he3;
//	printf("%d %d %d %d %d\n", k, a[k], b[k], c[k], ans);
}
signed main() {
	scanf("%lld", &T);
	while (T--) {
		scanf("%lld", &n);
		for (ans=0, i=1; i<=n; i++) scanf("%lld", &s[i]), z[i].clear();
		for (i=1; i<n; i++) scanf("%lld%lld", &x, &y), z[x].push_back(y), z[y].push_back(x);
		dfs(1, 0);
		printf("%lld\n", ans);
	}
	return 0;
}
