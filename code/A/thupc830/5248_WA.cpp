#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
signed main(){
	cin >> n;
	int lg = 0, h = (n + 1) / 2;
	while((1ll << lg) < n) lg++;
	int m = max(lg, h);
	cout << m << endl;
	for(int i = 0; i < m; i++){
		int l = i + 2;
		int tmp = i + m + 2;
		int r = (tmp <= n ? tmp - 1 : n);
		cout << l << " " << r << endl;
	}
	string s;
	cin >> s;
	int tot = 0;
	for(int i = 0; i < s.size(); i++) tot += s[i] - '0';
	if(!tot) cout << 1 << endl;
	else if(s[0] == '1') cout << tot + 1 << endl;
	else cout << 2 * m + 1 - tot << endl;
}