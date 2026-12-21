#include<bits/stdc++.h>
using namespace std;
string a[2];
int ch[2][26];
void solve() {
	memset(ch, 0, sizeof(ch));
	cin >> a[0] >> a[1];
	for(int i = 0; i < 2; ++i) {
		for(int j = 0; j < a[i].size(); ++j)
		++ch[i][a[i][j] - 'a'];
	}
	bool op = 1;
	for(int i = 0; i < 26; ++i) 
	  if(ch[0][i] % 2 != ch[1][i] % 2) op = 0;
	cout << op;
}
int main() {
	int t; cin >> t;
	while(t--) solve();
	return 0;
} 
