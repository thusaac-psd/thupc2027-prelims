#include <bits/stdc++.h>
using namespace std;
int cnt1[26], cnt2[26];
int main() {
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	int T; cin >> T; while(T--) {
		string s, t; cin >> s >> t;
		for(int i = 0;i < 26;i++) cnt1[i] = cnt2[i] = 0;
		for(auto c : s) cnt1[c - 'a']++;
		for(auto c : t) cnt2[c - 'a']++;
		for(int i = 0;i < 26;i++) cnt1[i] %= 2, cnt2[i] %= 2;
		bool flag = 1;
		for(int i = 0;i < 26;i++) if(cnt1[i] != cnt2[i]) flag = 0;
		cout << flag;
	} cout << endl;
	return 0;
}