#include <bits/stdc++.h>
// #define endl '\n'
#define pb push_back
#define rg(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
const int modx = 998'244'353;
const int MODX = 1e9 + 7;

void sol() {
	int n;
	cin >> n;
	int m = n + 1 >> 1, len = m;
	cout << m << endl;
	for (int i = 1; i <= m; i++) {
		cout << i << ' ' << i + m - 1 << endl;
	}
	cout.flush();
	string s;
	cin >> s;
	int os = 0, as = 0;
	for (int i = 0; i < m; i++)
		os |= s[i] & 1, as &= s[i] & 1;
	if (!os) {
		cout << n << endl;
		// return;
	}
	else if (as) {
		cout << m << endl;
		// return;
	}
	else if (s[0] & 1) {
		int r = m - 1;
		while (~s[r] & 1) r--;
		cout << r + 1 << endl;
	}
	else {
		int l = 0;
		while (~s[l] & 1) l++;
		cout << l + m << endl;
	}
	cout.flush();
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t = 1;
	// cin >> t;
	while (t--) sol(), cout.flush();
}