#include <bits/stdc++.h>
template <typename T>
bool read(T &x)
{
	int f = 1;
	char ch = getchar();
	while (!isdigit(ch))
	{
		if (ch == EOF) return 0;
		if (ch == '-') f = -1;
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
	if(x<0)putchar('-'),x=-x;
	if (x >= 10) put(x / 10);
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
signed main()
{
	puts("Mirror");
}