#include <stdio.h>
int main() {
	int n;
	scanf("%d", &n);
	printf("%d\n", (n + 1) / 2);
	for (int i = 1; i <= (n + 1) / 2; i++) {
		printf("%d %d\n", i, i + (n - 1) / 2);
	}
	fflush(stdout);
	int last, cnt = 0;
	for (int i = 0; i < (n + 1) / 2; i++) {
		char ch;
		scanf(" %c", &ch);
		cnt += (last = ch ^ 48);
	}
	printf("%d", last ? n + n % 2 - cnt : cnt ? cnt : n);
	return 0;
}