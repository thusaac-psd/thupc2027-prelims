#include <iostream>
using namespace std;

int buc[200];

bool empty() {
	for (char c = 'a'; c <= 'z'; c ++)
		if (buc[c]) return 0;
	return 1;
}

signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T;
	for (cin >> T; T --; ) {
		string s1, s2;
		cin >> s1 >> s2;
		for (char c = 'a'; c <= 'z'; c ++) buc[c] = 0;
		for (char c : s1) buc[c] ^= 1;
		for (char c : s2) buc[c] ^= 1;
		cout << empty();
	} return 0;
}