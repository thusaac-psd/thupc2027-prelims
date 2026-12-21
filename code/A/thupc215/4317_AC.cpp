//#include <cstdio>
//#include <iostream>
#include <bits/stdc++.h>

namespace Main {

using namespace std;

typedef long long LL;
typedef unsigned int UI;
typedef unsigned long long UL;
typedef __int128_t LI;

LL read() {
	static LL res, f, ch;
	f = 1;
	for (ch = getchar(); (ch < '0' || ch > '9') && ch != EOF; ch = getchar())
		if (ch == '-')
			f = -1;
	for (res = 0; ch >= '0' && ch <= '9'; ch = getchar())
		res = (res << 3) + (res << 1) + (ch & 15);
	return res * f;
}

constexpr bool T = 1;
constexpr int N = 0;

string a, b;
int ca[26], cb[26];

bool solve() {
	int n;
	cin >> a >> b;
	memset(ca, 0, sizeof(ca));
	memset(cb, 0, sizeof(cb));
	for (int i = 0; i < a.size(); ++i)
		++ca[a[i] - 'a'];
	for (int i = 0; i < b.size(); ++i)
		++cb[b[i] - 'a'];
	for (int i = 0; i < 26; ++i)
		if ((ca[i] ^ cb[i]) & 1)
			return 0;
	
	return 1;
}

void main() {
//	freopen("t.in", "r", stdin);
//	freopen("t.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t(1);
	if (T)
		cin >> t;
	while (t--)
		cout << solve();
	cout << "\n";
	return;
}

} // namespace Main

int main() {
	Main::main();
	return 0;
}


