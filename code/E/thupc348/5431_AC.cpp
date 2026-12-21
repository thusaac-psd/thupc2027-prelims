// #define Redshift_Debug
#ifdef Redshift_Debug
#define debug(...) fprintf(stderr, __VA_ARGS__)
#include <chrono>
#else
#define debug(...)
#endif
#include <iostream>
#include <string>
using namespace std;
const int N = 1e5 + 10;
int n, m, a[N], mx, res;
string s;
void run()
{
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin >> n;
	m = ((n + 1) >> 1);
	cout << m << '\n';
	for (int i = 1; i <= m; i++)
		cout << i << ' ' << n - m + i - 1 + (n & 1) << '\n';
	cout << flush;
	cin >> s;
	if (s[0] == '0' and s.back() == '0')
	{
		cout << n << endl;
		return;
	}
	if (s[0] == '1' and s.back() == '1')
	{
		cout << ((n + 1) >> 1) << endl;
		return;
	}
	if (s[0] == '0')
	{
		res = ((n + 1) >> 1) + s.find('1');
		cout << res << endl;
		return;
	}

	cout << s.find('0') << endl;
}
int main()
{
#ifdef Redshift_Debug
	auto st = chrono::high_resolution_clock::now();
#endif
	run();
#ifdef Redshift_Debug
	auto ed = chrono::high_resolution_clock::now();
	fprintf(stderr, "%.9lf\n", (ed - st).count() / 1e9);
#endif
}