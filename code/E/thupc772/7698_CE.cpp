#include <algorithm>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
int main() {
	int n;
	std::cin >> n;
	std::cout << (n + 1) / 2 << '\n';
	if ((n & 1) != 0) {
		for (int i = 2; i <= ((n + 1) / 2) + 1; i++) {
			std::cout << i << " " << std::min(n, i + ((n - 1) / 2)) << "\n";
		}
	} else {
		for (int i = 2; i <= (n / 2) + 1; i++) {
			std::cout << i << " " << i + (n / 2) - 1 << "\n";
		}
	}
	std::cout << std::flush;
	std::pmr::string s;
	std::cin >> s;
	size_t l = s.find_first_of('1'), r = s.find_first_not_of('1');
	if (l == std::pmr::string::npos) {
		std::cout << 1;
	} else if (r == std::pmr::string::npos) {
		std::cout << ((n + 1) / 2) + 1;
	} else if (l == 0) {
		std::cout << r + 1;
	} else {
		std::cout << l + 1 + (n / 2);
	}
	// std::clog << l << " " << r;
}
/*
[2, 5]
[3, 6]
[4, 7]
[5, 8]

1 in 1 => 0000
1 in 2 => 1000
1 in 3 => 1100
1 in 4 => 1110
1 in 5 => 1111
1 in 6 => 0111
1 in 7 => 0011
1 in 8 => 0001


[2, 6]
[3, 7]
[4, 8]
[5, 9]
[6, 9]

1 in 2 => 10000
1 in 3 => 11000
1 in 4 => 11100
1 in 5 => 11110
1 in 6 => 11111
1 in 7 => 01111
1 in 8 => 00111
1 in 9 => 00011
*/