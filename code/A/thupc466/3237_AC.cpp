
# include <iostream>
# include <cstdio>
# include <cmath>
# include <algorithm>
# include <cstring>
# include <vector>
# include <map>
# include <random>
# include <set>
# include <unordered_map>
# include <queue>
# include <cassert>
using namespace std;
const int MAXN = 1e6 + 10;
string A, B;
int cnt[26];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while (T--) {
		cin >> A >> B;
		memset(cnt, 0, sizeof cnt);
		for (char i : A) cnt[i - 'a']++;
		for (char i : B) cnt[i - 'a']--;
		bool flag = 1;
		for (int i = 0; i < 26; i++) {
			if (cnt[i] % 2 != 0) {
				flag = 0;
			}
		}
		cout << flag;
	}
	cout << endl ;
	return 0;
}