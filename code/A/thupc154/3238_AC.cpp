#include <bits/stdc++.h>
using namespace std;
string s,t; int cc[30];
void solve() {
	cin >> s >> t;
	for(int i = 0; i < 26; i++) cc[i] = 0;
	for(auto c:s) cc[c-'a']++; for(auto c:t) cc[c-'a']++;
	int ok = 1;
	for(int i = 0; i < 26; i++) ok &= (!(cc[i]&1));
	putchar(ok+'0');
}
int main() {
	cin.tie(0)->sync_with_stdio(false);
	int T; cin >> T; while(T--) solve();
	return 0;
}