#include <iostream>
#include <vector>
#include <queue>
#define ll long long
using namespace std;
const int N = 2e6 + 10;
int T;
int n;
ll a[N];
vector <int> s[N];
int q[N], fa[N];
ll f[N][2], ans;
void push(int u, ll x)
{
	if (x > f[u][0])
	{
		f[u][1] = f[u][0];
		f[u][0] = x;
	}
	else if (x > f[u][1])
	{
		f[u][1] = x;
	}
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while (T --)
	{
		cin >> n;
		for (int i = 1; i <= n; i ++)
		{
			cin >> a[i];
			f[i][0] = f[i][1] = max(0ll, a[i]);
		}
		for (int i = 1; i < n; i ++)
		{
			int u, v;
			cin >> u >> v;
			s[u].push_back(v);
			s[v].push_back(u);
		}
		q[1] = 1;
		fa[1] = 0;
		int tot = 1;
		for (int i = 1; i <= tot; i ++)
		{
			int u = q[i];
			for (int v : s[u])
			{
				if (v == fa[u]) continue;
				fa[v] = u;
				q[++ tot] = v;
			}
		}
		ll ans = 0;
		for (int i = n; i >= 1; i --)
		{
			int u = q[i];
			int p = fa[u];
			ll d = a[u] - a[p];
			ll x = f[u][0] - min(0ll, d);
			ll y = f[u][1] - max(0ll, d);
			if (p == 0)
			{
				ans = max(0ll, x) + max(0ll, y);
			}
			else
			{
				push(p, x);
				push(p, y);
			}
		}
		cout << ans << '\n';
		for (int i = 1; i <= n; i ++)
		{
			s[i].clear();
			f[i][0] = f[i][1] = 0;
		}
	}
	return 0;
}