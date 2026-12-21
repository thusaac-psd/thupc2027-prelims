#include <algorithm>
#include <iostream>
#include <vector>
#include <set>

inline int neighbor(std::set<int> &s, int p, int dir) {
	if (dir == 1) {
		auto it = s.upper_bound(p);
		return it == s.end() ? -1 : *it;
	} else {
		auto it = s.lower_bound(p);
		return it == s.begin() ? -1 : *(--it);
	}
}

class Testcase {
public:
	std::vector<int> a, t, ans;
	std::set<int> pos[2];
	int n;

	Testcase() {
		std::cin >> n;
		t.emplace_back(0);
		pos[0] = std::set<int>();
		pos[1] = std::set<int>();
		for (int i = 1; i <= n; i++) {
			char ch;
			std::cin >> ch;
			t.emplace_back(ch ^ 48);
			pos[0].insert(i);
		}
		a.assign(n + 1, 0);
	}

	void set(int p, int x) {
		pos[a[p]].erase(p);
		pos[a[p] = x].insert(p);
	}

	void opt(int p) {
		if (int L = neighbor(pos[a[p]], p, -1); L != -1)
			set(L, !a[p]);
		if (int R = neighbor(pos[a[p]], p, 1); R != -1)
			set(R, !a[p]);
		set(p, !a[p]);
		ans.emplace_back(p);
	}

	void build_l(int l, int r, int pad_r) {
		for (int i = l; i <= r; i++) {
			if (!t[i]) continue;
			if (i + 1 > r) opt(i);
			else if (!t[i + 1])
				opt(i + 1), opt(i + 2), i++;
			else if (i + 2 <= r && t[i + 2])
				opt(i + 1), i += 2;
			else if (i + 2 <= r)
				opt(i + 1), opt(pad_r), opt(pad_r - 1), i++;
			else opt(i + 1), i++;
		}
	}

	void build_r(int l, int r, int pad_l) {
		for (int i = r; i >= l; i--) {
			if (!t[i]) continue;
			if (i - 1 < l) opt(i);
			else if (!t[i - 1])
				opt(i - 1), opt(i - 2), i--;
			else if (i - 2 >= l && t[i - 2])
				opt(i - 1), i -= 2;
			else if (i - 2 >= l)
				opt(i - 1), opt(pad_l), opt(pad_l + 1), i--;
			else opt(i - 1), i--;
		}
	}

	void solve() {
		if (t[n] == t[n - 1]) build_l(1, n, n);
		else if (t[1] == t[2]) build_r(1, n, 1);
		else {
			int k = -1;
			for (int i = 1; i + 2 <= n; i++)
				if (t[i] == t[i + 1] && t[i] == t[i + 2])
					k = i;
			if (k == -1) return std::cout << "-1\n", void();
			
			if (k + 3 <= n) build_r(k + 3, n, k);
			if (k >= 2) build_l(1, k - 1, k + 2);
			if (t[k] != a[k]) opt(k + 1);
		}

		std::cout << ans.size() << '\n';
		for (int x : ans) std::cout << x << ' ';
		std::cout << '\n';
	}
};

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);

	int T;
	std::cin >> T;
	while (T--) {
		Testcase().solve();
	}

	return 0;
}