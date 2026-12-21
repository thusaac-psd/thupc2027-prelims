#include <bits/stdc++.h>

typedef long long ll;

const ll MAX = 5e6 + 5;

ll n, ans;
char s[MAX];

int main() {
	scanf("%lld", &n);
	printf("%lld\n", (n + 1) / 2);
	for (ll i = 1, l = 1, r = (n + 1) / 2; i <= (n + 1) / 2; ++i, ++l, ++r) {
		printf("%lld %lld\n", l, r);
	}
	fflush(stdout);
	scanf("%s", s + 1);
	ll ansl = 1, ansr = n;
	if (s[1] == '1') {
		for (ll i = 1, l = 1, r = (n + 1) / 2; i <= (n + 1) / 2; ++i, ++l, ++r) {
			if (s[i + 1] != '1') { ans = l; break; }
		}
	} else if (s[(n + 1) / 2] == '1') {
		for (ll i = (n + 1) / 2, l = (n + 1) / 2, r = (n + 1) / 2 * 2 - 1; i >= 1; --i, --l, --r) {
			if (s[i - 1] != '1') { ans = r; break; }
		}
	} else { ans = n; }
	printf("%lld", ans);
	fflush(stdout);
}
