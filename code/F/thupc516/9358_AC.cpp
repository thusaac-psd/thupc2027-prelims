#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using i64 = long long;
using u64 = unsigned long long;

using std::cin;
using std::cout;

using std::array;
using std::map;
using std::pair;
using std::string;
using std::tuple;
using std::vector;

using std::all_of;
using std::endl;
using std::max;
using std::min;

u64 lowbit(u64 x) {
	return x & -x;
}

struct BIT {

	vector<u64> t;
	u64 n;

	BIT(u64 len): t(len + 1), n(len) {}

	void inc(u64 i) {
		for(; i <= n; i += lowbit(i))
			++t[i];
	}

	u64 prefix(u64 i) {
		u64 res = 0;
		for(; i; i -= lowbit(i))
			res += t[i];
		return res;
	}
};

void run() {

	u64 n;
	cin >> n;

	vector<u64> a(n);
	for(u64 &x : a) {
		cin >> x;
		// S += x;
	}

	// consider all 1s
	// only possible when n = 2^u 3^v

	// each x can only be transfured to 2^u 3^v x

	vector<u64> b(a);
	for(u64 &x : b) {
		x /= lowbit(x);
		for(; x % 3 == 0; x /= 3);
	}
	if(any_of(b.begin(), b.end(), [&](u64 x) {
		return x != b[0];
	})) {
		cout << "No\n";
		return;
	}

	u64 S = 0;
	for(u64 &x : a) {
		x /= b[0];
		S += x;
	}
	u64 E2 = 0, E3 = 0;
	for(u64 x = S; !(x & 1);  x >>= 1, ++E2);
	for(u64 x = S; x % 3 == 0; x /= 3, ++E3);

	vector<u64> indices[39][61] = {};
	u64 maxcol = 0, maxrow = 0;
	for(u64 i = 0; i < n; ++i) {
		u64 x = a[i];
		u64 e2 = 0, e3 = 0;
		for(; !(x & 1);  x >>= 1, ++e2);
		for(; x % 3 == 0; x /= 3, ++e3);
		indices[E3 - e3][E2 - e2].push_back(i + 1);
		maxrow = max(maxrow, E3 - e3);
		maxcol = max(maxcol, E2 - e2);
	}

	vector<array<u64, 4>> history;
	auto merge2 = [&](u64 x, u64 y) {
		history.push_back(array<u64, 4>{2, x, y, 0});
		return min(x, y);
	};
	auto merge3 = [&](u64 x, u64 y, u64 z) {
		history.push_back(array<u64, 4>{3, x, y, z});
		return min(x, min(y, z));
	};

	for(u64 col = maxcol; col; --col) {
		u64 require = 0;
		for(u64 row = 0; row <= maxrow; ++row) {
			require *= 3;
			if(indices[row][col].size()) {
				if(indices[row][col].size() >= require) {
					u64 remain = indices[row][col].size() - require;
					for(; remain >= 2; remain -= 2) {
						u64 x = indices[row][col].back();
						indices[row][col].pop_back();
						u64 y = indices[row][col].back();
						indices[row][col].pop_back();
						indices[row][col - 1].push_back(merge2(x, y));
					}
					require = remain;
				}
				else {
					require = require - indices[row][col].size();
				}
			}
		}
		if(require) {
			cout << "No\n";
			return;
		}
		for(u64 row = maxrow; ~row; --row) {
			u64 remain = indices[row][col].size() - require;
			for(; remain >= 3; remain -= 3) {
				u64 x = indices[row][col].back();
				indices[row][col].pop_back();
				u64 y = indices[row][col].back();
				indices[row][col].pop_back();
				u64 z = indices[row][col].back();
				indices[row][col].pop_back();
				indices[row - 1][col].push_back(merge3(x, y, z));
			}
			if(remain) {
				u64 x = indices[row][col].back();
				indices[row][col].pop_back();
				u64 y = indices[row][col].back();
				indices[row][col].pop_back();
				indices[row][col - 1].push_back(merge2(x, y));
			}
		}
	}

	{
		for(u64 row = maxrow; row; --row) {
			u64 remain = indices[row][0].size();
			for(; remain >= 3; remain -= 3) {
				u64 x = indices[row][0].back();
				indices[row][0].pop_back();
				u64 y = indices[row][0].back();
				indices[row][0].pop_back();
				u64 z = indices[row][0].back();
				indices[row][0].pop_back();
				indices[row - 1][0].push_back(merge3(x, y, z));
			}
			if(remain) {
				cout << "No\n";
				return;
			}
		}
	}

	cout << "Yes\n";
	cout << history.size() << "\n";
	for(auto &[w, x, y, z] : history) {
		if(w == 2) {
			cout << w << " " << x << " " << y << "\n";
		}
		else {
			cout << w << " " << x << " " << y << " " << z << "\n";
		}
	}
}

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	u64 T;
	cin >> T;
	while(T--)
		run();
	return 0;
}