#include <bits/stdc++.h>
template <typename T>
bool read(T &x)
{
	int f = 1;
	char ch = getchar();
	while (!isdigit(ch))
	{
		if (ch == EOF)
			return 0;
		if (ch == '-')
			f = -1;
		ch = getchar();
	}
	x = 0;
	while (isdigit(ch))
	{
		x = (x << 1) + (x << 3) + (ch ^ '0');
		ch = getchar();
	}
	x *= f;
	return 1;
}
template <typename T, typename... t>
bool read(T &x, t &...oth)
{
	return read(x) && read(oth...);
}
template <typename T>
void put(T x)
{
	if (x < 0)
		putchar('-'), x = -x;
	if (x >= 10)
		put(x / 10);
	putchar((x % 10) ^ '0');
}
template <typename T, typename... t>
void put(T x, t... oth)
{
	put(x);
	put(oth...);
}
template <typename T>
void write(T x)
{
	put(x);
	putchar('\n');
}
template <typename T, typename... t>
void write(T x, t... oth)
{
	put(x);
	putchar(' ');
	write(oth...);
}
// #define int long long
using namespace std;
constexpr int N = 4e6 + 10;
int p[N], pre[N], tab[N][23];
int ump[N];
vector<int> buc[N << 1];
vector<int> xs[N << 1];
void solve()
{
	int res = 0;
	int n;
	read(n);
	int cnt = 0, mx = 0;
	for (int i = 1; i <= n; i++)
		read(p[i]), cnt += (p[i] == i ? 1 : 0), pre[i] = pre[i - 1] + (p[i] == i ? 1 : 0);
	mx = cnt;
	for (int k = 1; (1 << k) <= n; k++)
	{
		vector<int> idx;
		for (int j = 0; j < (1 << k); j++)
		{
			xs[tab[j][k] - j + N].push_back(j);
			idx.push_back(tab[j][k] - j + N);
		}
		int len = (1 << k);
		for (int i = 1; i <= n; i++)
			ump[i] = 0;
		for (int i = 1; i <= n; i++)
		{
			for (int j : xs[p[i] - i + N])
			{
				res++;
				if (i - j <= n && i - j >= 1)
					ump[i - j]++;
			}
		}
		for (int i = 1; i <= (n - len + 1); i++)
		{
			mx = max(mx, ump[i] + cnt - (pre[i + len - 1] - pre[i - 1]));
		}
		for(int i:idx)xs[i].clear();
	}
	for (int i = 1; i <= n; i++)
		pre[i] = 0;
	write(mx, res);
}
signed main()
{
	tab[0][1] = 0;
	tab[1][1] = 1;
	for (int i = 2; i < 22; i++)
	{
		for (int j = 0; j < (1 << (i - 1)); j++)
		{
			tab[j][i] = tab[j][i - 1] << 1;
			tab[j | (1 << (i - 1))][i] = (tab[j][i - 1] << 1) | 1;
		}
	}
	int t;
	read(t);
	while (t--)
		solve();
}
/*
u 在 以l为开始时成为被记入答案的点当且仅当 rev(u-l)=p_u-l
令x=u-l
rev(x)=p_u+x-u
rev(x)-x=p_u-u
枚举u，开一个桶
对于每个x（x必然在0~len-1）遍历(rev(x)-x)这个桶，算出l，对于每个l，计算贡献
*/