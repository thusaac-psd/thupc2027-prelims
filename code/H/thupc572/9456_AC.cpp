#include <bits/stdc++.h>
#define rep(i, l, r) for(int i=l, _=r; i<=_; ++i)
using namespace std;
typedef long long ll;
const int mN = 2e6+9;
int n, a[mN];
vector<int> ver[mN];

ll p[mN], m[mN], pm[mN];
ll dfs(int x, int fa) {
	if(a[x] < 0) {
		p[x] = -a[x], m[x] = 0;
	} else {
		m[x] = a[x], p[x] = 0;
	}
	ll lim[2] = {0, 0};
	ll ans = 0;	// 已经移动 lim[0] 步后的代价。但是不考虑移动 lim[0] 步本身产生的代价。
	for(int y: ver[x]) if(y!=fa) {
		ans += dfs(y, x);
		ll limy0 = max(0ll, min(p[y] - p[x], m[y] - m[x]));
		ll limy1 = max(0ll, max(p[y] + pm[y] - p[x], m[y] + pm[y] - m[x]));
		// printf("check %d %d:\n", x, y);
		// printf("\tlim: %lld %lld <- %lld %lld\n", lim[0], lim[1], limy0, limy1);
		// printf("\tans: %lld\n", ans);
		ans -= min(p[x], p[y]) + min(m[x], m[y]);
		ans -= limy0 * 2;
		if(limy0 <= lim[0]) {
			if(limy1 <= lim[0]) {
				ans -= (limy1 - limy0);
			} else {	// limy0 <= lim[0] < limy1
				ll newLim0 = min(limy1, lim[1]);
				// assert(limy0 == lim[0]);
				ans -= (lim[0] - limy0);
				ans -= (newLim0 - lim[0]) * 2;
				lim[0] = newLim0;
				lim[1] = max(limy1, lim[1]); 
			}
		} else {	// lim[0] < limy0
			if(lim[1] <= limy0) {
				ans -= (lim[1] - lim[0]);
				lim[0] = limy0, lim[1] = limy1;
			} else {	// lim[0] < limy0 < lim[1]
				ans -= (limy0 - lim[0]);
				ll newLim0 = min(limy1, lim[1]);
				ans -= (newLim0 - limy0) * 2;
				lim[0] = newLim0;
				lim[1] = max(limy1, lim[1]); 
			}
		}
		// printf("\tlim: %lld %lld\n", lim[0], lim[1]);
		// printf("\tans: %lld\n", ans);
	}
	p[x] += lim[0], m[x] += lim[0];
	pm[x] = lim[1] - lim[0];
	ans += p[x] + m[x];
	// printf("dfs %d:\n", x);
	// printf("\tlim: %lld %lld\n\tp, m, pm: %lld %lld %lld\n", lim[0], lim[1], p[x], m[x], pm[x]);
	// printf("\tcost: %lld\n", ans);
	return ans;
}


int main() {
	int T_T;
	scanf("%d", &T_T);
	while(T_T--) {
		rep(i, 1, n) {
			ver[i].clear();
		}
		scanf("%d", &n);
		rep(i, 1, n) {
			scanf("%d", a+i);
		}
		rep(__, 2, n) {
			int u, v;
			scanf("%d%d", &u, &v);
			ver[u].push_back(v);
			ver[v].push_back(u);
		}
		ll ans = dfs(1, 0);
		printf("%lld\n", ans);
	}
}