#include<bits/stdc++.h>
using namespace std;

namespace Soyorin {
typedef long long ll;
typedef unsigned char uchar;

inline namespace MyIO {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

inline namespace Base {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())
	
	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

int n, m; string str;
void Anonchan() {
	cin >> n;
	m = (n + 1) / 2;
	cout << m << endl, cout.flush();
	for (int i = 1; i <= m; ++i) cout << i << ' ' << i + m - 1 << endl, cout.flush();
	cout.flush();
	cin >> str;
	int k = count(str.begin(), str.end(), '1');
	if (k == 0) cout << n << endl, cout.flush();
	else if (str[0] == '1') cout << k << endl, cout.flush();
	else {
		#warning assert
		assert(str.back() == '1');
		cout << (m * 2 - 1) - k + 1 << endl, cout.flush();
	}
	return;
}
}
int main() {
	Soyorin::Anonchan();
	return 0;
}
