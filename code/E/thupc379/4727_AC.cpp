#include <bits/stdc++.h>
namespace xuan_never {
using namespace std;
// #define int long long
typedef long long ll;
#define fi first
#define se second
#define b_s basic_string
int n, an;
void init() {}
void mian() {
	init();
	cin >> n, an = n + 1 >> 1;
	cout << an << '\n';
	for (int i = 1; i <= an; ++i)
		cout << i << ' ' << i + an - 1 << '\n';
	cout << flush;
	string res; cin >> res;
	int c1 = 0;
	for (char c : res) c1 += c == '1';
	if (res[0] == '0') {
		cout << n - c1 - (n & 1 ^ 1) + 1 << '\n';
	} else {
		cout << c1 << '\n';
	}
	cout << flush;
}
#undef int
} using namespace xuan_never;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false), cout.tie(nullptr);
//	init();
	int T = 1;
//	cin >> T;
	while (T--) mian();
	return 0;
}
