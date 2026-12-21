#include <bits/stdc++.h>
#define ll long long
using namespace std;
int x[1600];
int y[1600];
int solve() {
	string a, b;
	cin >> a >> b;
	for (int i = 'a'; i <= 'b'; i++) {
		x[i] = y[i] = 0;
	}
	for (int i = 0; i < a.size(); i++) {
		x[a[i]]++;
	}
	for (int i = 0; i < b.size(); i++) {
		y[b[i]]++;
	}
	for (int i = 'a'; i <= 'b'; i++) {
		if (x[i] % 2 != y[i] % 2) return 0;
	}
	return 1;
}
int main() {
    int T;
    cin >> T;
    while (T--) {
    	cout<<solve();
	}
    return 0;
}