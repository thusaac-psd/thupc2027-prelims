#include <bits/stdc++.h>

typedef long long ll;

const ll MAX = 5e6 + 5;

ll n, ans;
char s[MAX];

int main() {
	scanf("%lld", &n);
	printf("%lld\n", n / 2);
	for (ll i = 1, l = 1, r = n / 2 + 1; i <= n / 2; ++i, ++l, ++r) {
		printf("%lld %lld\n", l, r);
	}
	fflush(stdout);
	scanf("%s", s + 1);
	ll ansl = 1, ansr = n;
	if (s[1] == '1') {
		for (ll i = 1, l = 1, r = n / 2 + 1; i <= n / 2; ++i, ++l, ++r) {
			if (s[l + 1] != '1') { ans = l; break; }
		}
	} else if (s[n / 2] == 1) {
		for (ll i = 1, l = n / 2, r = (n - n % 2); i <= n / 2; ++i, --l, --r) {
			if (s[r - 1] != '1') { ans = r; break; }
		}
	} else { ans = n; }
	printf("%lld", ans);
	fflush(stdout);
}
