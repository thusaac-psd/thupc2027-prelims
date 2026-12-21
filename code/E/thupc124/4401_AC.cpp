#include <bits/stdc++.h>
using namespace std;
int n;
string s;
int main()
{
	cin >> n;
	cout << ((n + 1) >> 1) << '\n';
	for (int i = 1; i <= ((n + 1) >> 1); ++i) cout << i << ' ' << i + ((n - 1) >> 1) << '\n';
	cout << flush;
	cin >> s;
	if (s[0] == '1') cout << count(s.begin(), s.end(), '1') << endl;
	else cout << ((n + 1) >> 1) + count(s.begin(), s.end(), '0') << endl;
	return 0;
}