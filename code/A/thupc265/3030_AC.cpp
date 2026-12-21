#include <bits/stdc++.h> 
using namespace std;
int T, c[26];
string a, b;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while(T --) {
		cin >> a >> b;
		int fl = 1;
		for(int i = 0; i < a.size(); i ++) c[a[i] - 'a'] ++;
		for(int i = 0; i < b.size(); i ++) c[b[i] - 'a'] --;
		for(int i = 0; i < 26; i ++) {
			if(abs(c[i]) & 1) fl = 0;
			c[i] = 0;
		}
		cout << fl;
	}
}