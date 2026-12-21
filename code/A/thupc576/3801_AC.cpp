#include<bits/stdc++.h>
using namespace std;

void solve(){
	string a, b; cin >> a >> b;
	map<char, int> cnt1, cnt2;
	for(int i = 1; i <= (int)a.size(); ++i) cnt1[a[i - 1]]++;
	for(int i = 1; i <= (int)b.size(); ++i) cnt2[b[i - 1]]++;
	for(int i = 0; i < 26; ++i){
		if((cnt1['a' + i] & 1) != (cnt2['a' + i] & 1)) return cout << "0", void();
	}
	cout << 1;
}

signed main(){ 
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);

	int T; cin >> T;
	while(T--) solve();

	return 0;
}