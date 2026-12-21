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
#define int long long
using namespace std;
constexpr int N = 1e5 + 10;
char s[N];
signed main()
{
	int n;
	read(n);
	int m = (n + 1) >> 1;
	write(m);
	for (int i = 1; i <= m; i++)
	{
		write(i, i + m - 1);
	}
	fflush(stdout);
	fflush(stdin);
	scanf("%s", s + 1);
	int cnt = 0;
	for (int i = 1; i <= m; i++)
		cnt += s[i] - '0';
	if (s[1] == '1')
		write(cnt);
	else
		write(m * 2 - cnt);
	fflush(stdout);
}