#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

const int mod = 1e9 + 7, N = 2005;
vector<int> e[N];
int a[N], r, dep[N], F[N], num[N], d, k, cnt;
bool good[N];
int stk[N], top;
bool cmp(int x, int y)
{
	return a[x] != a[y] ? a[x] < a[y] : x < y;
}
void dfs(int x, int f)
{
	dep[x] = (!f ? 0 : dep[f] + 1);
	num[x] = 1;
	stk[++top] = x;
	for(auto y: e[x])
		if(y != f)
			dfs(y, x);
	good[x] = 0;
	if(cmp(r, x) && a[x] - a[r] == dep[x] + k)
		good[x] = 1;
	if(good[x] && d > 0)
		num[stk[top - d + 1]]++;
	top--;
}
void work(int x, int f)
{
	int p = 1, c = 0;
	F[x] = 0;
	for(auto y: e[x])
		if(y != f)
		{
			work(y, x);
			c = ((ll)c * num[y] + (ll)p * F[y]) % mod;
			p = (ll)p * num[y] % mod;
		}
	p = (p + mod - 1) % mod;
	if(!d)
		F[x] = (c + (good[x] ? c + 1 : 0)) % mod;
	else
		F[x] = (c + p) % mod;
}
void solve()
{
	int n, i, j, u, v, ans = 0;
	scanf("%d%d", &n, &k);
	d = (k > 0 || k & 1) ? -1 : -k / 2;
	for(i = 1; i <= n; i++)
		e[i].clear();
	for(i = 1; i < n; i++)
	{
		scanf("%d%d", &u, &v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(i = 1; i <= n; i++)
		scanf("%d", a + i);
	if(d == -1)
	{
		for(i = 1; i <= n; i++)
		{
			r = i;
			dfs(i, 0);
			ans++;
			for(j = i + 1; j <= n; j++)
				if(abs(a[i] - a[j]) == dep[j] + k)
					ans++;
		}
		printf("%d\n", ans);
		return ;
	}
	for(i = 1; i <= n; i++)
	{
		r = i;
		dfs(i, 0);
		work(i, 0);
		ans = (ans + F[i] + 1) % mod;
	}
	printf("%d\n", ans);
}

int main()
{
	int t;
	scanf("%d", &t);
	while(t--)
		solve();
	return 0;
}