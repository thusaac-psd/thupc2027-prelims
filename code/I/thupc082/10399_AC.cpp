#include<bits/stdc++.h>
using namespace std;
#define int long long
using vec = pair<int, int>;

vec operator - (vec A, vec B) { return {A.first - B.first, A.second - B.second}; }
int operator * (vec A, vec B) { return A.first * B.second - A.second * B.first; }

void solve() {
	vec a, b, c, A, B, C;
	cin >> a.first >> a.second >> b.first >> b.second >> c.first >> c.second;
	cin >> A.first >> A.second >> B.first >> B.second >> C.first >> C.second;
	vec p = b - a, q = c - a, P = B - A, Q = C - A; bool flag = 0;
	if(make_pair(p, q) == make_pair(P, Q)) flag = 1;
	if(make_pair(q - p, q) == make_pair(P, Q)) flag = 1;
	if(make_pair(p, p - q) == make_pair(P, Q)) flag = 1;
	if(make_pair(vec{0, 0} - q, p - q) == make_pair(P, Q)) flag = 1;
	if(make_pair(q - p, vec{0, 0} - p) == make_pair(P, Q)) flag = 1;
	if(make_pair(vec{0, 0} - q, vec{0, 0} - p) == make_pair(P, Q)) flag = 1;
	if(!flag) { cout << "No\n"; return; }
	vec delta = A - a;
	int i = p * q, j = delta * q, k = p * delta;
	if(j % i || k % i) { cout << "No\n"; return; }
	int aaa = j / i, bbb = k / i;
	if((aaa % 3 + 3) % 3 == (bbb % 3 + 3) % 3) cout << "Yes\n";
	else cout << "No\n";
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	// For Problem with file IO
	// #ifndef CPH
	//   freopen(".in", "r", stdin);
	//   freopen(".out", "w", stdout);
	// #endif
	int t = 1;
	cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}