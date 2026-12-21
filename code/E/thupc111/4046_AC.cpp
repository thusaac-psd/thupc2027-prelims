#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1000005;
int X[MAXN];
int main() {
	int n; scanf("%d", &n);
	int m = (n + 1) / 2; printf("%d\n", m);
	if (n & 1) {
		for (int i = 1; i <= m; i++) {
			printf("%d %d\n", i, i + m - 1);
		}
	}
	else {
		for (int i = 1; i <= m; i++) {
			printf("%d %d\n", i, i + m - 1);
		}
	}
	fflush(stdout);
	for (int i = 1; i <= m; i++) {
		int l = i, r = i + m;
		char ch; while ((ch = getchar()) <= ' ');
		if (ch == '1') X[l]++, X[r]--; else X[1]++, X[l]--, X[r]++;
	}
	for (int i = 2; i <= n; i++) X[i] += X[i - 1];
	for (int i = 1; i <= n; i++) if (X[i] == m) printf("%d\n", i);
	fflush(stdout);
}