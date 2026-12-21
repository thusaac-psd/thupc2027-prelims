#include <bits/stdc++.h>
using i64 = long long;
constexpr int B2 = 78, B3 = 49;
int main() {
	//freopen("in.txt", "r", stdin);
	std::ios::sync_with_stdio(false), std::cin.tie(0);
	int T;
	std::cin >> T;
	std::vector<std::vector<std::vector<int>>> vec(B2, std::vector<std::vector<int>>(B3));
	while(T --) {
		int n;
		std::cin >> n;
		std::vector<i64> a(n);
		std::vector<std::tuple<int, int, int>> b;
		int limx = 1e9;
		int limy = 1e9;
		for(int i = 0; i < B2; i ++) {
			for(int j = 0; j < B3; j ++) {
				vec[i][j].clear();
			}
		}
		for(auto &x : a) {
			std::cin >> x;
			int cnt2 = 0, cnt3 = 0;
			while(x % 2 == 0) x /= 2, cnt2 ++;
			while(x % 3 == 0) x /= 3, cnt3 ++;
			limx = std::min(limx, cnt2);
			limy = std::min(limy, cnt3);
			b.emplace_back(cnt2, cnt3, b.size() + 1);
			// std::cout << x << ' ' << cnt2 << ' ' << cnt3 << '\n';
		}
		if(std::count(a.begin(), a.end(), a[0]) != n) {
			std::cout << "No\n";
			continue;
		}
		int flag = 1;
		std::sort(b.begin(), b.end());
		for(auto &[x, y, id] : b) {
			if(x >= limx + B2 || y >= limy + B3) {
				flag = 0;
				break;
			}
		}
		if(!flag) {
			std::cout << "No\n";
			continue;
		}
		for(auto [x, y, id] : b) {
			vec[x - limx][y - limy].emplace_back(id);
			// std::cout << id << ":" << x  - limx << ' ' << y - limy << '\n';
		}
		std::vector<std::string> ans;
		int tot = n;
		auto op = [&](int x, int y, int d) {
			// std::cout << d << ' ' << x << ' ' << y << '\n';
			if(d == 2) {
				tot --;
				assert(vec[x][y].size() >= 2);
				int a = vec[x][y].back();
				vec[x][y].pop_back();
				int b = vec[x][y].back();
				vec[x][y].pop_back();
				ans.emplace_back("2 " + std::to_string(a) + " " + std::to_string(b));
				vec[x + 1][y].emplace_back(std::min(a, b));
			} else {
				tot -= 2;
				assert(vec[x][y].size() >= 3);
				int a = vec[x][y].back();
				vec[x][y].pop_back();
				int b = vec[x][y].back();
				vec[x][y].pop_back();
				int c = vec[x][y].back();
				vec[x][y].pop_back();
				ans.emplace_back("3 " + std::to_string(a) + " " + std::to_string(b) + " " + std::to_string(c));
				vec[x][y + 1].emplace_back(std::min({a, b, c}));
			}
		};
		for(int i = 0; i < B2 && flag; i ++) {
			if(tot == 1) break;
			std::vector<int> qwq(B3);
			for(int j = 0; j < B3; j ++) {
				qwq[j] = ((j ? qwq[j - 1] : 0) + vec[i][j].size()) % 2;
			}
			std::vector<int> need(B3);
			if(qwq[B3 - 1]) {
				for(int j = 0; j < B3; j ++) {
					if(tot == 1) break;
					if(vec[i][j].size() % 3 != 0) {
						flag = 0; break;
					}
					while(vec[i][j].size()) op(i, j, 3);
				}
				if(tot != 1) flag =0 ;
				break;
			} 
			for(int j = B3 - 1; j >= 1; j --) {
				if(vec[i][j].size() < need[j]) {
					need[j - 1] = (need[j] - vec[i][j].size()) * 3;
				} else if(vec[i][j].size() == need[j] + 1) {
					need[j - 1] = 3;
				} else {
					need[j - 1] = qwq[j - 1] ? 3 : 0;
				} 
			}

			if(vec[i][0].size() < need[0] || vec[i][0].size() == need[0] + 1) {
				flag = 0; break;
			}

			for(int j = 0; j < B3; j ++) {
				for(int t = 0; t < need[j] / 3; t ++) op(i, j, 3);
				if(tot == 1) break;
				if(vec[i][j].size() % 2 == 1) {
					if(vec[i][j].size() == 1){
						flag = 0;break;
					}
					op(i, j, 3);
				}
				while(vec[i][j].size()) op(i, j, 2);
			}
		}
		if(!flag) {
			std::cout << "No\n";
		} else {
			std::cout << "Yes\n";
			for(auto s : ans) {
				std::cout << s << '\n';
			}
		}

	}
	return 0;
}