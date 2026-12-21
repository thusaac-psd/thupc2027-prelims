#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

// #define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

int cnt[26];
string s;

void solve() {
	rep(i, 0, 25) cnt[i] = 0;
	cin >> s;
	for(char ch : s) ++cnt[ch - 'a'];
	cin >> s;
	for(char ch : s) --cnt[ch - 'a'];
	rep(i, 0, 25) if(cnt[i] & 1) {
		cout << 0; return;
	}
	cout << 1;
	return;
}

signed main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T = 1; cin >> T;
	while(T--) solve();
	return 0;
}