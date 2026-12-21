#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 7;
int m, n;
string s;

int main(){
	ios::sync_with_stdio(false);
	cin >> n;
	m = (n + 1) / 2; cout << m << endl;
	for(int i = 1; i <= m; ++i){
		cout << i << " " << min(n, i + m - 1) << endl; 
	}
	cin >> s;
	int l = m + 1, r = 0;
	for(int i = 1; i <= m; ++i){
		if(s[i - 1] == '1') l = min(l, i), r = max(r, i);
	}
	if(l == 1 && r <= m) cout << r << endl;
	else cout << m + l - 1 << endl;
	return 0;
}