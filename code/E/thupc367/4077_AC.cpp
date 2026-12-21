#include <bits/stdc++.h>

using namespace std;

int n, m;
int f[200010];
pair<int, int> ans[200010]; int idx;
int s[200010];
int s1[200010];

int main() {
	ios::sync_with_stdio(false); cin.tie(nullptr);

	cin >> n;

	m = (n + 1) / 2;
	cout << (n + 1) / 2 << endl;
	for (int i = 1; i <= (n + 1) / 2; ++i) {
		ans[i] = {i, i + (n + 1) / 2 - 1};
		cout << i << ' ' << i + (n + 1) / 2 - 1 << endl;
	}

	string S; cin >> S; int cnt = 0;
	for (int i = 0; i < m; ++i) {
		if (S[i] == '0') {
			s[ans[i + 1].first]++;
			s[ans[i + 1].second + 1]--;
		} else {
			++cnt;
			s1[ans[i + 1].first]++;
			s1[ans[i + 1].second + 1]--;
		}
	}

	for (int i = 1; i <= n; ++i) s[i] += s[i - 1], s1[i] += s1[i - 1];

	for (int i = 1; i <= n; ++i) {
		// cout << s[i] << ' ' << s1[i] << "\n";
		if (!s[i] && s1[i] == cnt) { 
			cout << i << endl;
			return 0;
		}
	}

	return 0;
}