// templates (if included) are from https://cplib.alfredbao.cn/
#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n;
inline void ask(int n) {
	int hu = (n + 1) / 2, hd = n / 2;
	cout << (n + 1) / 2 << endl;
	for (int i = 1; i <= hu; i++) {
		cout << i << ' ' << i + hd << endl;
	}
	std::string s;
	cin >> s, s = ' ' + s;
	int c = count(s.begin(), s.end(), '1');
	if (c == 0) {
		cout << (n + 1) << endl;
	} else if (s[1] == '1') {
		cout << c << endl;
	} else {
		cout << n + 1 - c << endl;
	}
}
inline void optimizeIO(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
	optimizeIO(), cin >> n;
	if (n % 2 == 0) {
		ask(n - 1);
	} else {
		ask(n);
	}

	return 0;
}
