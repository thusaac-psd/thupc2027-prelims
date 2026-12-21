#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

const int N = 2e6 + 5;
const ll inf = 1e18;
vector<int> e[N];
int p[N];
ll a[N], b[N], pa[N], pb[N], qa[N], qb[N], r[N], F[N], G[N];
void dfs(int x, int f)
{
	pair<ll, ll> ta, tb;
	ll u, v;
	ta = tb = make_pair(0, 0);
	for(auto y: e[x])
		if(y != f)
		{
			dfs(y, x);
			if(a[y] > ta.first)
			{
				ta.second = ta.first;
				ta.first = a[y];
			}
			else
				ta.second = max(ta.second, a[y]);
			if(b[y] > tb.first)
			{
				tb.second = tb.first;
				tb.first = b[y];
			}
			else
				tb.second = max(tb.second, b[y]);
		}
	a[x] = ta.first;
	b[x] = tb.first;
	a[x] = max(a[x], b[x] + p[x]);
	b[x] = max(b[x], a[x] - p[x]);
	for(auto y: e[x])
		if(y != f)
		{
			u = (ta.first == a[y] ? ta.second : ta.first);
			v = (tb.first == b[y] ? tb.second : tb.first);
			u = max(u, v + p[x]);
			v = max(v, u - p[x]);
			pa[y] = u;
			pb[y] = v;
		}
}
array<ll, 3> work(ll qa, ll qb, ll r, ll pa, ll pb)
{
	ll d1 = pa - qa;
	ll d2 = pb - qb;
	if(d1 > d2)
		swap(d1, d2);
	d1 -= r;
	return {max(d1, 0ll) + max(d2, 0ll), max(-d2, 0ll), max(-d1, 0ll)};
}
void dfs2(int x, int f)
{
	ll d;
	G[x] = inf;
	// printf("!!%d, %lld %lld %lld %lld %lld\n", x, a[x], b[x], pa[x], pb[x], F[x]);
	for(auto y: e[x])
		if(y != f)
		{
			auto o = work(qa[x], qb[x], r[x], pa[y], pb[y]);
			qa[y] = pa[y] + o[1];
			qb[y] = pb[y] + o[1];
			r[y] = o[2] - o[1];
			F[y] = F[x] + o[0];
			dfs2(y, x);
			G[x] = min(G[x], G[y]);
		}
	G[x] = min(G[x], F[x] + work(qa[x], qb[x], r[x], a[x], b[x])[0]);
}
void solve()
{
	int n, i, u, v;
	scanf("%d", &n);
	for(i = 1; i <= n; i++)
	{
		scanf("%d", p + i);
		e[i].clear();
	}
	for(i = 1; i < n; i++)
	{
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	F[1] = 0;
	dfs(1, 0);
	dfs2(1, 0);
	printf("%lld\n", G[1]);
}

int main()
{
	int t;
	scanf("%d", &t);
	while(t--)
		solve();
	return 0;
}