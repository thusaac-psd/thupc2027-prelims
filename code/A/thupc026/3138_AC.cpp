#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define fi first
#define se second
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--) 
#define rep(i, l, r) for (int i = l; i < (int)(r); i++)
#define per(i, r, l) for (int i = (r) - 1; i >= (int)(l); i--)
#define FileIO(name) \
	freopen(name ".in", "r", stdin); \
	freopen(name ".out", "w", stdout)

const int S = 26;

void solve() {
	string A, B;
	cin >> A >> B;

	vi c(S);
	for (auto ch : A) {
		c[ch - 'a'] ^= 1;
	}
	for (auto ch : B) {
		c[ch - 'a'] ^= 1;
	}

	rep(i, 0, S) {
		if (c[i]) {
			cout << "0";
			return;
		}
	}

	cout << "1";
}

int main() {
	int T;
	for (qio(), cin >> T; T--; solve());
	cout << '\n';
	return 0;
}

// Before it's too late...
