#include <bits/stdc++.h>
using namespace std;
#define int long long
string s, t;
int cnt[26];
void solve(){
	cin >> s >> t;
	memset(cnt, 0, sizeof(cnt));
	for (auto i : s)
		cnt[i - 'a'] ^= 1;
	for (auto i : t)
		cnt[i - 'a'] ^= 1;
	for (int i = 0;i < 26;i++){
		if (cnt[i]){
			cout << 0;
			return;
		}
	}
	cout << 1;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T; cin >> T;
	while (T--) solve();
}
