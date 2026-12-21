#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll T;
string a, b;
ll n, m;
int cnt1[30], cnt2[30];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while (T--) {
		memset(cnt1, 0, sizeof(cnt1));
		memset(cnt2, 0, sizeof(cnt2));
		cin >> a >> b;
		n = a.size();
		m = b.size();
		if ((n & 1) != (m & 1)) {
			cout << '0';
			continue;
		}
		for (int i = 0; i < n; i++)
			cnt1[a[i] - 'a']++;
		for (int i = 0; i < m; i++)
			cnt2[b[i] - 'a']++;
		bool flg = 1;
		for (int i = 0; i < 26; i++) {
			if ((cnt1[i] & 1) != (cnt2[i] & 1)) {
				cout << 0;
				flg = 0;
				break;
			}
		}
		if (flg)
			cout << 1;
	}
	return 0;
}
//1交换顺序（最终排列顺序随意，只要统计b里面的字母就行）
//2将两个相同字母变成另外两个相同字母
//