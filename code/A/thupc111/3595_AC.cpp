#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2000005;
char s[MAXN], t[MAXN];
int main() {
	int _; scanf("%d", &_); while (_--) {
		scanf("%s %s", s + 1, t + 1);
		int n = strlen(s + 1), m = strlen(t + 1);
		vector<int> w(26);
		for (int i = 1; i <= n; i++) w[s[i] - 'a'] ^= 1;
		for (int i = 1; i <= m; i++) w[t[i] - 'a'] ^= 1;
		bool flg = 1; for (int i = 0; i < 26; i++) flg &= !w[i];
		putchar("01"[flg]);
	}
}