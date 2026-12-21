#include <bits/stdc++.h>
using namespace std;
int n; vector <pair<int,int> > e;
int main() {
	cin >> n;
	for(int i = 1; i + 2 <= n; i += 3) e.push_back({i, i + 1}), e.push_back({i + 1, i + 2});
	if(n % 3 == 2) e.push_back({n, n});
	cout << e.size() << endl;
	for(auto x : e) cout << x.first << " " << x.second << endl;
	string a; cin >> a;
	int j = 0;
	for(int i = 1; i + 2 <= n; i += 3) {
		if(a[j] == '1' && a[j+1] == '1') {
			cout << i + 1 << endl;
			return 0;
		}
		else if(a[j] == '1' && a[j+1] == '0') {
			cout << i << endl;
			return 0;
		}
		else if(a[j] == '0' && a[j+1] == '1') {
			cout << i + 2 << endl;
			return 0;
		}
		j += 2;
	}
	if(n % 3 == 1) {
		cout << n << endl;
	}
	else {
		if(a[j] == '1') cout << n << endl;
		else cout << n - 1 << endl;
	}
	return 0;
}