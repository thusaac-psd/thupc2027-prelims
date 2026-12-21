#include <bits/stdc++.h>
using namespace std;

#define FOR(x, y, z) for(int (x) = (y); (x) <= (z); (x)++)
#define ROF(x, y, z) for(int (x) = (y); (x) >= (z); (x)--)
#define pb push_back
#define mp make_pair

int cnt[10000];

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);

	int T; cin >> T;
	while(T--){
		string s, t;
		cin >> s >> t;
		FOR(i, 'a', 'z') cnt[i] = 0;
		for(auto i : s) cnt[i] ^= 1;
		for(auto i : t) cnt[i] ^= 1;
		int flg = 0;
		FOR(i, 'a', 'z') flg |= cnt[i];
		cout << 1-flg;
	}
	cout << "\n";
	return 0;
}