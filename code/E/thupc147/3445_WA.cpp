// templates (if included) are from https://cplib.alfredbao.cn/
#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
inline void optimizeIO(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
	int n;
	optimizeIO(), cin >> n;
	cout << n - 1 << endl;
	for (int i = 1; i < n; i++) {
		cout << i << ' ' << i << endl;
	}
	std::string s;
	cin >> s;
	for (int i = 1; i < n; i++) {
		if (s[i - 1] == '1') {
			cout << i << endl;
			return 0;
		}
	}
	cout << n << endl;
	return 0;
}
