#include <bits/stdc++.h>
using namespace std;
typedef pair<string, int> PSI;

int t;
signed main() {
    ios::sync_with_stdio(0);
    cin >> t;
    while(t--) {
    	map<char, int> cnt1, cnt2;
        string a, b;
        cin >> a >> b;
        for (char i : a) cnt1[i]++;
		for (char i : b) cnt2[i]++;
		bool f = 1;
		for (char i = 'a'; i <= 'z'; i++)
			if (cnt1[i] % 2 != cnt2[i] % 2) f = 0;
		cout << f;
    }
    return 0;
}