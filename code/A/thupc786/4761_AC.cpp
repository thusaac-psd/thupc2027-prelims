#include <bits/stdc++.h>
using namespace std;
#define int long long
int T, pa, pb;
string A, B;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while (T--) {
		cin >> A >> B, pa = 0, pb = 0;
		for (char c : A) pa ^= 1 << (c - 'a');
		for (char c : B) pb ^= 1 << (c - 'a');
		cout << (pa == pb);
	}
	return 0;
}