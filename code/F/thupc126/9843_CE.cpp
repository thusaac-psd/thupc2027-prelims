#include <cassert>
#include <iostream>

using LL = long long;

const int N = 2e5 + 5;

int n;
LL a[N];
int x[N], y[N];
int X, Y;
std::vector <int> v[40][64];

struct Operation {
	int sz, x, y, z;
};
std::vector <Operation> ans;

void operate (int x, int y, int op) {
	if (op == 2) {
		assert(y < Y);
		assert(v[x][y].size() >= 2);
		int i = v[x][y].back(); v[x][y].pop_back();
		int j = v[x][y].back(); v[x][y].pop_back();
		ans.push_back({2, i, j, -1});
		v[x][y + 1].push_back(i);
	} else {
		assert(x < X);
		assert(v[x][y].size() >= 3);
		int i = v[x][y].back(); v[x][y].pop_back();
		int j = v[x][y].back(); v[x][y].pop_back();
		int k = v[x][y].back(); v[x][y].pop_back();
		ans.push_back({3, i, j, k});
		v[x + 1][y].push_back(i);
	}
}

bool OneMore (int x, int y) {
	if (!y) return false;
	while (v[x][y - 1].size() < 2) {
		if (!OneMore(x, y - 1))
			return false;
	}
	operate(x, y - 1, 2);
	return true;
}

void solve () {
	LL sum = 0;
	std::cin >> n;
	for (int i = 1; i <= n; ++ i) {
		std::cin >> a[i];
		sum += a[i];
		x[i] = 0, y[i] = 0;
		for (; a[i] % 3 == 0; a[i] /= 3) x[i] ++ ;
		for (; a[i] % 2 == 0; a[i] /= 2) y[i] ++ ;
	}
	X = 0, Y = 0;
	for (; sum % 3 == 0; sum /= 3) X ++ ;
	for (; sum % 2 == 0; sum /= 2) Y ++ ;
	a[0] = sum;
//	for (int i = 0; i <= n; ++ i)
//		std::cerr << a[i] << " \n"[i == n];
	for (int i = 1; i <= n; ++ i)
		if (a[i - 1] != a[i]) {
			std::cout << "No\n";
			return;
		}
	
	for (int i = 0; i <= X; ++ i)
		for (int j = 0; j <= Y; ++ j)
			v[i][j].clear();
	for (int i = 1; i <= n; ++ i)
		v[x[i]][y[i]].push_back(i);
	
	ans.clear();
	for (int i = 0; i < X; ++ i) {
//		std::cerr << "i = " << i << ":";
//		for (int j = 0; j <= Y; ++ j)
//			std::cerr << v[i][j].size() << " \n"[j == Y];
		for (int j = Y; ~j; -- j) {
			while (v[i][j].size() % 3) {
				if (!OneMore(i, j)) {
					std::cout << "No\n";
					return;
				}
			}
			while (v[i][j].size()) {
				operate(i, j, 3);
			}
		}
	}
	for (int j = 0; j < Y; ++ j) {
		if (v[X][j].size() % 2) {
			std::cout << "No\n";
			return;
		}
		while (v[X][j].size()) {
			operate(X, j, 2);
		}
	}
	if (!v[X][Y].size()) {
		std::cout << "No\n";
		return;
	}
//	assert(v[X][Y].size() == 1);
	
	std::cout << "Yes\n";
	std::cout << ans.size() << "\n";
	for (auto [sz, x, y, z] : ans) {
		if (sz == 2) std::cout << "2 " << x << " " << y << "\n";
		else std::cout << "3 " << x << " " << y << " " << z << "\n";
	}
}

int main () {
	
	int t;
	std::cin >> t;
	while (t -- )
		solve();
	
	return 0;
}