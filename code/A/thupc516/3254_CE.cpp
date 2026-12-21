#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using u64 = unsigned long long;

using std::cin;
using std::cout;

using std::array;
using std::pair;
using std::ranges::sort;
using std::tuple;
using std::vector;

using std::string;

void run() {

	string s, t;
	cin >> s >> t;
	u64 a[26] = {}, b[26] = {};
	for(char c : s) ++a[c - 'a'];
	for(char c : t) ++b[c - 'a'];

	bool ok = true;
	for(u64 i = 0; i < 26; ++i)
		ok &= !((a[i] ^ b[i]) & 1);
	cout << (ok ? '1' : '0');
}

int main() {

	cin.tie(nullptr)->sync_with_stdio(false);
	u64 T;
	cin >> T;
	while(T--) run();
	return 0;
}