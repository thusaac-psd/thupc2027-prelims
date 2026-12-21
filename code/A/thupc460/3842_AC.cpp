#include <bits/stdc++.h>
//#define int long long
using namespace std;

namespace FastIO {
	template<typename T = int> T read() {
		T x = 0;
		int f = 1;
		char c = getchar();
		while (!isdigit(c)) {
			if (c == '-')
				f = ~f + 1;
			c = getchar();
		}
		while (isdigit(c)) {
			x = (x << 3) + (x << 1) + (c ^ 48);
			c = getchar();
		}
		return x * f;
	}
	template<typename T> void write(T x) {
		if (x < 0) {
			putchar('-');
			x = -x;
		}
		if (x > 9)
			write(x / 10);
		putchar(x % 10 + '0');
	}
	template<typename T> void Write(T x, char c = '\n') {
		write(x);
		putchar(c);
	}
}
using namespace FastIO;

namespace Cute_wsx {
	signed main() {
		ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
		int T;
		cin >> T;
		while (T--) {
			string s, t;
			cin >> s >> t;
			int c[26] = {0};
			for (auto i : s)
				c[i - 'a']++;
			for (auto i : t)
				c[i - 'a']++;
			bool f = 1;
			for (int i = 0; i < 26; i++)
				if (c[i] % 2)
					f = 0;
			cout << f;
		}
		return 0;
	}
}

signed main() {
	return Cute_wsx::main();
}
//暴力写完也要对拍！
//TLE?极限数据？
//MLE?Memory Limit=?
//RE?
//WA?
