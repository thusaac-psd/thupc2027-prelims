#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const ll MAXN = 2e5 + 5;
ll n;
vector <pair <ll, ll>> seg;
ll d[MAXN];
ll d2[MAXN];
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);     cout.tie(0);
	cin >> n;
	if(n % 2 == 0) {
		n--;
	}
	for(int i = 1; i <= (n + 1) / 2; i++)
		seg.push_back({i, i + (n + 1) / 2 - 1});
	cout << (n + 1) / 2 << "\n";
	for(pair <ll, ll> it:seg) {
		cout << it.first << " " << it.second << "\n";
	}
	cout.flush();
	string s;
	cin >> s;
	bool flag = 1, f2 = 1;
	ll cnt = 0;
	for(int i = 0; i < s.size(); i++) {
		if(s[i] == '1') {
			d[seg[i].first]++;
			d[seg[i].second + 1]--;
			flag = 0;
			cnt++;
		}
		else {
			d2[seg[i].first]++;
			d2[seg[i].second + 1]--;
			f2 = 0;
		}
	}
	if(flag) {
		cout << n + 1;
		cout.flush();
		return 0;
	}
	if(f2) {
		cout << (n + 1) / 2;
		cout.flush();
		return 0;
	}
	for(int i = 1; i <= n; i++) {
		d[i] += d[i - 1];
		d2[i] += d2[i - 1];
		if(d[i] == cnt && d2[i] == 0) {
			cout << i << "\n";
			cout.flush();
			return 0;
		}
	}
	return 0;
}