#include <string.h>
#include <stdio.h>
int main() {
	static int p[30];
	int n;
	scanf("%d", &n);
	while (n--) {
		memset(p, 0, sizeof p);
		for (int i = 0; i < 2; i++) {
			char ch = getchar();
			while (ch < 'a' || 'z' < ch) ch = getchar();
			while('a' <= ch && ch <= 'z') {
				p[ch - 'a'] ^= 1;
				ch = getchar();
			}
		}
		int ans = 0;
		for (int i = 0; i < 26; i++)
			ans = ans | p[i];
		printf("%d", !ans);
	}
	return 0;
}