#include <bits/stdc++.h>
using namespace std;
int main() {
	int T; cin >> T;
	string ans;
	while(T--) {
		string a, b; 
		cin >> a >> b;
		if(a.size() % 2 != b.size() % 2) {
			ans.push_back('0');
			continue;
		}
		vector <int> cnta(26, 0), cntb(26, 0);
		for(auto u : a) cnta[u - 'a']++;
		for(auto u : b) cnta[u - 'a']++;
		bool flag = true;
		for(int i = 0; i < 26; ++i) {
			if((cnta[i] % 2) != (cntb[i] % 2)) {
				flag = false;
				break;
			}
		}
		if(flag == true) ans.push_back('1');
		else ans.push_back('0');
	}
	cout << ans << "\n";
	return 0;
}