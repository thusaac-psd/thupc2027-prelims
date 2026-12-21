#include <bits/stdc++.h>
using namespace std;

int n;
char S[100471];
int main() {
	scanf("%d", &n);
	int m = (n % 2 == 0 ? n / 2 : n / 2 + 1);
	printf("%d\n", m);
	for (int i = 1; i <= m; i++) {
		printf("%d %d\n", i, i + n / 2 - 1);
	}
	fflush(stdout);
	scanf("%s", S + 1);
	if (*min_element(S + 1, S + n + 1) == *max_element(S + 1, S + n + 1)) {
		printf("%d\n", S[1] == '0' ? n : m);
	} else if (S[1] == '1') {
		printf("%d\n", count(S + 1, S + n + 1, '1'));
	} else {
		printf("%d\n", n - count(S + 1, S + n + 1, '1'));
	}
}
