#include<bits/stdc++.h>
using namespace std;


int n;

void work() {
	cin >> n;
	int d = (n + 1) / 2;
	cout << d << endl;
	for(int i = 1; i <= d; i++) {
		cout << i << ' ' << i + d - 1 << endl;
	}
	string s;
	cin >> s; s = " " + s;
	int l = d, r = 0;
	for(int i = 1; i <= d; i++) {
		if(s[i] == '1') 
			l = min(l, i), r = max(r, i);
	}
	if(l > r) {
		cout << n << endl;
		return ;
	} else {
		cout << r + l - 1 << endl;
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	int t = 1;
	while(t--) work();

	return 0;
}