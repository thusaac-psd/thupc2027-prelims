#include <cstdint>
#include <iostream>
#include <vector>

using i32 = int32_t;
using i64 = int64_t;
using u32 = uint32_t;
using u64 = uint64_t;

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	u32 n;
	std::cin >> n;
	u32 m = (n + 1) >> 1;
	std::cout << m << std::endl << std::flush;
	for (u32 i = 0; i < m; ++i) {
		std::cout << i + 1 << ' ' << i + m << std::endl << std::flush;
	}
	std::vector<u32> in(m, 0);
	for (u32 i = 0; i < m; ++i) {
		char c;
		std::cin >> c;
		in[i] = c ^ 48;
	}
	if (in[0] == 0 && in.back() == 0) {
		std::cout << n << std::endl << std::flush;
	} else if (in[0] == 1 && in.back() == 1) {
		std::cout << m << std::endl << std::flush;
	} else if (in.back() == 0) {
		for (u32 i = 0; i < m; ++i) {
			if (in[i] == 0) {
				std::cout << i << std::endl << std::flush;
				break;
			}
		}
	} else if (in[0] == 0) {
		for (u32 i = m - 1; !(i >> 31); --i) {
			if (in[i] == 0) {
				std::cout << i + m + 1 << std::endl << std::flush;
				break;
			}
		}
	}
	return 0;
}
