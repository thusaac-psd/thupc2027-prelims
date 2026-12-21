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
		cout << i << ' ' << n - m + i - 1 << '\n';
	cout << flush;
	cin >> s;
	res = n;
	for (int i = 0; i < m; i++)
		if (s[i] == '1')
			a[i + 1]++, a[n - m + i + 1]--;
	for (int i = 1; i <= n; i++)
		a[i] += a[i - 1];
	for (int i = 1; i <= n; i++)
	{
		if (a[i] > mx)
			res = i, mx = a[i];
	}
	cout << res << endl;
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