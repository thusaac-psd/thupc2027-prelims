#include <bits/stdc++.h>

typedef long long ll;

const ll MAX = 5e6 + 5;

ll n;
char s[MAX];

int main() {
	scanf("%lld", &n);
	printf("%lld\n", (n + 1) / 2);
	for (ll i = 1, l = 1, r = n / 2 + 1; i <= (n + 1) / 2; ++i, ++l, ++r) {
		printf("%lld %lld\n", l, r);
	}
	fflush(stdout);
	scanf("%s", s + 1);
	ll ansl = 1, ansr = n;
	for (ll i = 1, l = 1, r = n / 2 + 1; i <= (n + 1) / 2; ++i, ++l, ++r) {
		if (s[i] == '1') {
			ansl = std::max(l, ansl);
			ansr = std::min(r, ansr);
		}
	}
	printf("%lld", ansl);
	fflush(stdout);
}
