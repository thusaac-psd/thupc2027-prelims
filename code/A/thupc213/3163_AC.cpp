#include <bits/extc++.h>

using namespace std;

const int N = 1e5 + 5;

int T, ct[26];
string s, t;

int main(){
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	cin >> T;
	for(; T; T--){
		cin >> s >> t;
		fill(&ct[0], &ct[26], 0);
		for(int i = 0; i < s.size(); i++)
			ct[s[i] - 'a'] ^= 1;
		for(int i = 0; i < t.size(); i++)
			ct[t[i] - 'a'] ^= 1;
		int flag = 1;
		for(int i = 0; i < 26; i++)
			flag &= !ct[i];
		cout << flag;
	}
	return 0;
}