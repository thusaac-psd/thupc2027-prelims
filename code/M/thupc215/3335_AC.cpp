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

constexpr bool T = 0;
constexpr int N = 0;

void solve() {
	int n;
//	cin >> n;
	cout << "Mirror\n";
	return;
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
		solve();
	return;
}

} // namespace Main

int main() {
	Main::main();
	return 0;
}


