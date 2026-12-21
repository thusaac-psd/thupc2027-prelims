#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define L(i, l, r) for (ll i = (l); i <= (r); i ++)
#define R(i, r, l) for (ll i = (r); i >= (l); i --)
namespace Sednorote {
	string a, b;
	ll cnt[30], cnt1[30];
	void sol() {
		cin >> a >> b;
		ll n = a.size();
		ll m = b.size();
		a = ' ' + a, b = ' ' + b;
		L(i, 0, 25) cnt[i] = cnt1[i] = 0;
		L(i, 1, n) cnt[a[i] - 'a'] ++;
		// cout << m << "^^^\n";
		L(i, 1, m) cnt1[b[i] - 'a'] ++;
		// cout << "---\n";
		bool flg = 1;
		L(i, 0, 25) {
			if ((cnt[i] - cnt1[i]) & 1) flg = 0;
		}
		cout << flg;
	}
	void main() {
		ll t;
		cin >> t;
		while (t--) {
			sol();
		}
	}
} 
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	Sednorote::main();
	return 0;
}
