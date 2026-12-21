#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
const int M = 2e5 + 5;
typedef long long ll;
const double eps = 1e-6;
typedef unsigned long long uint64;
typedef unsigned int uint32;
const ll linf = 0x3f3f3f3f3f3f3f3f;
const int inf = 0x3f3f3f3f;
const ll mod = 1e9 + 7;
int cnt[30];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	string a;
	string b;
	int t;
	cin >> t;
	while (t--) {
		cin >> a >> b;
		memset(cnt, 0, sizeof cnt);
		for (char ch : a) {
			cnt[ch - 'a' + 1]++;
		}
		for (char ch : b) {
			cnt[ch - 'a' + 1]--;
		}
		bool flag = 1;
		for (int i = 1; i <= 26; i++) {
			if (cnt[i] % 2) {
				flag = 0;
				break;
			}
		}
		cout << flag;
	}
	cout << "\n";
	return 0;
}