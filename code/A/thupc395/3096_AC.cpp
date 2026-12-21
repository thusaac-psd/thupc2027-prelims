#include <bits/stdc++.h>

using namespace std;
using ll = long long;
bitset<1000> emp, st1, st2;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	string s1, s2;
	cin >> t;
	while (t--) {
		cin >> s1 >> s2;
		st1 = emp;
		st2 = emp;
		for (auto c : s1) st1[c] = st1[c] ^ 1;
		for (auto c : s2) st2[c] = st2[c] ^ 1;

		cout << (st1 == st2);
	}
}