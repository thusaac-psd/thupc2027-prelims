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
using std::string;
using std::tuple;
using std::vector;

using std::endl;
using std::max;
using std::min;

void run() {

	u64 n;
	cin >> n;

	u64 m = (n + 1) >> 1;
	cout << m << endl;
	vector<pair<u64, u64>> querys;
	for(u64 L = 1, R = n >> 1; R < n; ++L, ++R) {
		querys.emplace_back(L, R);
		cout << L << " " << R << endl;
	}
	string s;
	cin >> s;

	bool has = false;
	u64 l = 1, r = n;
	for(u64 i = 0; i < m; ++i) {
		if(s[i] - '0') {
			has = true;
			// intersect
			auto [L, R] = querys[i];
			// l r L R
			l = max(l, L);
			r = min(r, R);
		}
	}
	if(has) {
		cout << l << endl;
		return;
	}
	else {
		cout << n << endl;
		return;
	}
}

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	// u64 T;
	// cin >> T;
	// while(T--)
		run();
	return 0;
}