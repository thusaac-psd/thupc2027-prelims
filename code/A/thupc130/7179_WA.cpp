#include <bits/stdc++.h>
#define ll long long
using namespace std;
int x[1600];
int y[1600];
int aaa[160000];
void solve(int t) {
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
	bool fl = true;
	for (int i = 'a'; i <= 'b'; i++) {
		if (x[i] % 2 != y[i] % 2) fl = false;
	}
	aaa[t] = fl;
}
int main() {
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
    	solve(t);
	}
    for (int t = 1; t <= T; t++) {
    	cout << aaa[t];
	}
    return 0;
}