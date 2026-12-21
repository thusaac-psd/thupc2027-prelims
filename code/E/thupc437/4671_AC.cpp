#include <bits/stdc++.h>
using namespace std;

int n, f[100001];

int main() {
	scanf("%d", &n);
	printf("%d\n", (n + 1) / 2);
	for (int i = 1; i <= (n + 1) / 2; i++)
		printf("%d %d\n", i, i + (n - 1) / 2);
	fflush(stdout);
	string s;
	cin >> s;
	s = " " + s;
	if (s[1] == '0') {
		for (int i = 2; i <= (n + 1) / 2; i++)
			if (s[i] == '1') {
				printf("%d", i + (n - 1) / 2);
				fflush(stdout);
				return 0;
			}
		printf("%d", n);
		fflush(stdout);
	} else {
		for (int i = 2; i <= (n + 1) / 2; i++)
			if (s[i] == '0') {
				printf("%d", i - 1);
				fflush(stdout);
				return 0;
			}
		printf("%d", (n + 1) / 2);
		fflush(stdout);
	}
}