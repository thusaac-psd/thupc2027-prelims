// #define Redshift_Debug
#ifdef Redshift_Debug
#define debug(...) fprintf(stderr, __VA_ARGS__)
#include <chrono>
#else
#define debug(...)
#endif
#include <cstring>
#include <iostream>
#include <string>
using namespace std;
const int N = 1e6 + 10;
string a, b;
int cnt[26], cnt2[26];
void init_global()
{
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
}
void init_local()
{
	cin >> a >> b;
}
void run()
{
	memset(cnt, 0, sizeof cnt);
	memset(cnt2, 0, sizeof cnt2);
	for (auto &i : a)
		cnt[i - 'a'] ^= 1;
	for (auto &i : b)
		cnt2[i - 'a'] ^= 1;
	for (int i = 0; i < 26; i++)
	{
		if (cnt[i] != cnt2[i])
		{
			putchar('0');
			return;
		}
	}
	putchar('1');
}
int main()
{
#ifdef Redshift_Debug
	auto st = chrono::high_resolution_clock::now();
#endif
	int T = 1;
	init_global();
	cin >> T;
	while (T--)
	{
		init_local();
		run();
	}
	putchar('\n');
#ifdef Redshift_Debug
	auto ed = chrono::high_resolution_clock::now();
	fprintf(stderr, "%.9lf\n", (ed - st).count() / 1e9);
#endif
}