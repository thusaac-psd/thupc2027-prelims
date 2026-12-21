#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fin(x) freopen(#x ".in", "r", stdin);
#define fout(x) freopen(#x ".out", "w", stdout);
#define file(x) fin(x) fout(x)
int t, da;
string S, T;
bool f[26];
signed main() {
	cin.tie(0) -> sync_with_stdio(false);
	cin >> t;
	while(t--) {
		memset(f, 0, sizeof f), da = 0;
		cin >> S >> T;
		for (int i = 0; i < (int) S.length(); ++i) f[S[i] - 'a'] ^= 1;
		for (int i = 0; i < (int) T.length(); ++i) f[T[i] - 'a'] ^= 1;
		for (int i = 0; i < 26; ++i) da |= f[i];
		cout << !da;
	}
}