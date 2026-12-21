#include <bits/stdc++.h>

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int T;
	cin >> T;
	while (T--) {
		string A, B;
		cin >> A >> B;
		int cntA[26]{}, cntB[26]{};
		for (char c : A) cntA[c - 'a']++;
		for (char c : B) cntB[c - 'a']++;
		[&]() {
			for (int x = 0; x < 26; x++)
				if (cntA[x] % 2 != cntB[x] % 2) {
					cout << 0;
					return ;
				}
			cout << 1;
		}();
	}
	return 0;
}