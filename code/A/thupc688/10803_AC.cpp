#include<bits/stdc++.h>
using namespace std;
map<char, int> mp;
signed main() {
	//freopen("a.out", "w", stdout);
	int n;
	cin >> n;
	while (n--) {
		mp.clear();
		string a, b;
		cin >> a >> b;
		int lena, lenb;
		lena = a.size();
		lenb = b.size();
		for (int i = 0;i < lena;i++) {
			mp[a[i]]++;
		}
		for (int i = 0;i < lenb;i++) {
			mp[b[i]]++;
		}
		int flag = 0;
		for (int i = 0;i < 26;i++) {
			if (mp[char(97 + i)] % 2 == 1) {
				cout << 0;
				flag = 1;
				break;
			}
		}
		if (flag == 0) {
			cout << 1;
		}
	}
}