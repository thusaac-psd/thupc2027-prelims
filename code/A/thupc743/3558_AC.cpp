#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 5;
string a, b;
int tota[30], totb[30];
void solve() {
	for(int i = 0; i < 26; i++) tota[i] = totb[i] = 0;
	cin >> a >> b;
	for(int i = 0; i < a.size(); i++) tota[a[i] - 'a']++;
	for(int i = 0; i < b.size(); i++) totb[b[i] - 'a']++;
	for(int i = 0; i < 26; i++) if(tota[i] % 2 != totb[i] % 2) return cout << "0", void();
	cout << "1";
}
	

signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}
/*
bc bc
*/