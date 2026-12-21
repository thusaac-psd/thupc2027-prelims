#include <bits/stdc++.h>
using namespace std;
int to[30], too[30];

int main() {
	int t;
	cin >> t;
	while (t--) {
		string a, b;
		cin >> a >> b;
		for (char c : a)
			to[c - 'a' + 1]++;
		for (char c : b)
			too[c - 'a' + 1]++;
		int f = 1;
		for (int i = 1; i <= 26; i++) {
			if ((to[i] % 2) != (too[i] % 2))
				f = 0;
		}
		cout << f;
		for (int i = 1; i <= 26; i++)
			to[i] = too[i] = 0;
	}
}