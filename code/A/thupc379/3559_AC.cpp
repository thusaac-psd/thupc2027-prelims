#include <bits/stdc++.h>
namespace xuan_never {
using namespace std;
// #define int long long
typedef long long ll;
#define fi first
#define se second
#define b_s basic_string
string s, t;
int cs[26], ct[26];
void init() {
	memset(cs, 0, sizeof cs),
	memset(ct, 0, sizeof ct);
}
void mian() {
	init();
	cin >> s >> t;
	if (s.size() & 1 ^ t.size() & 1)
		return cout << "0", void();
	for (char c : s) ++cs[c - 'a'];
	for (char c : t) ++ct[c - 'a'];
	for (int i = 0; i < 26; ++i) {
		cs[i] &= 1, ct[i] &= 1;
		if (cs[i] != ct[i])
			return cout << "0", void();
	}
	cout << "1";
}
#undef int
} using namespace xuan_never;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false), cout.tie(nullptr);
//	init();
	int T = 1;
	cin >> T;
	while (T--) mian();
	return 0;
}
