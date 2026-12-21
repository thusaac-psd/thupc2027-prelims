#include <bits/stdc++.h>
#define int long long
#define rd read()
using namespace std;
inline int read() {
	int x = 0; char ch = getchar();
	while (ch < '0' || ch > '9') ch = getchar();
	while (ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
	return x;
}
const int N = 1e5 + 5;
string s, t;
int c1[N], c2[N];
inline void solve() {
	for (int i = 'a'; i <= 'z'; ++i) c1[i] = 0, c2[i] = 0;
	cin >> s >> t;
	for (int i = 0; i < s.size(); ++i) c1[s[i]]++;
	for (int i = 0; i < t.size(); ++i) c2[t[i]]++;
	for (int i = 'a'; i <= 'z'; ++i) if ((c1[i] & 1) != (c2[i] & 1)) return cout << 0, void();
	cout << 1;
}
signed main() {
	ios::sync_with_stdio(0); cin.tie(0), cout.tie(0);
	int T; cin >> T; while (T--) solve();
	return 0;
}