#include <bits/stdc++.h>
using namespace std;
int n; vector <pair<int,int> > e;
int main() {
	cin >> n;
	if(n == 2) {
		cout << 1 << '\n'; cout.flush();
		cout << 1 << " " << 1 << '\n'; cout.flush();
		string a; cin >> a;
		if(a[0] == '1') cout << 1 << '\n';
		else cout << 2 << '\n';
		cout.flush();
		return 0;
	}
	if(n == 3) {
		cout << 2 << '\n'; cout.flush();
		cout << 1 << " " << 1 << '\n'; cout.flush();
		cout << 2 << " " << 2 << '\n'; cout.flush();
		string a; cin >> a;
		if(a[0] == '1') cout << 1 << '\n';
		else if(a[1] == '1') cout << 2 << '\n';
		else cout << 3 << '\n';
		cout.flush();
		return 0;
	}
	for(int i = 1; i < n; i += 2) e.push_back({i, i + 1});
	for(int i = 2; i < n; i += 4) e.push_back({i, i + 1});
	cout << e.size() << '\n'; cout.flush();
	for(auto x : e) { cout << x.first << " " << x.second << '\n'; cout.flush(); }
	string a; cin >> a;
	int flag = 0, j = 0;
	for(int i = 1; i < n; i += 2, j++)
		if(a[j] == '1') flag = i;
	if(!flag) { cout << n << '\n'; cout.flush(); return 0; }
	for(int i = 2; i < n; i += 4, j++) {
		if(flag + 1 == i) {
			if(a[j] == '1') cout << i << '\n';
			else cout << i - 1 << '\n';
			cout.flush();
			return 0;
		}
		else if(flag == i + 1) {
			if(a[j] == '1') cout << i + 1 << '\n';
			else cout << i + 2 << '\n';
			cout.flush();
			return 0;
		}
	}
	return 0;
}