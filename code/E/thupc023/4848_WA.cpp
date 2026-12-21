#include <bits/stdc++.h>
using namespace std;
int n;
int main() {
	cin >> n;
	cout << n - 1 << '\n';
	for(int i = 1; i < n; i++) cout << i << " " << i << '\n';
	string a; cin >> a;
	for(int i = 1; i < n; i++) { if(a[i-1] == '1') { cout << i << '\n'; return 0; } }
	cout << n << '\n';
	return 0;
}