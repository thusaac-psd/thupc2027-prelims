#include <bits/stdc++.h>
using namespace std;

#define int long long

int t, x[3], y[3], u[3], v[3];
vector<int> help(vector<int> u) {
	if (u[0] <= min(u[1], u[2])) {
		return u;
	} else if (u[0] >= max(u[1], u[2])) {
		return {u[1] + u[2] - u[0], u[1], u[2]};
	} else if (u[1] >= u[2]) {
		return {u[0], u[1], u[0] + u[1] - u[2]};
	} else {
		return {u[0], u[0] + u[2] - u[1], u[2]};
	}
}

void print(vector<int> u) {
	printf("%lld %lld %lld\n", u[0], u[1], u[2]);
}

int check(vector<int> u, vector<int> v) {
	u = help(u);
	v = help(v);
	if ((u[1] > u[2]) != (v[1] > v[2])) {
		return 0;
	}
	sort(u.begin(), u.end());
	sort(v.begin(), v.end());
	if (min(u[1] - u[0], u[2] - u[1]) != min(v[1] - v[0], v[2] - v[1])) {
		return 0;
	}
	if (u[2] - u[0] != v[2] - v[0]) {
		return 0;
	}
	// print(u); print(v);
	if ((u[0] - v[0]) % __gcd(3 * min(u[1] - u[0], u[2] - u[1]), u[2] - u[0] - 2 * min(u[1] - u[0], u[2] - u[1])) != 0) {
		return 0;
	}
	return 1;
}

signed main() {
	scanf("%lld", &t);
	while (t--) {
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", &x[i], &y[i]);
		}
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", &u[i], &v[i]);
		}
		for (int i = 0; i < 100; i++) {
			int p = rand() % 2001 - 1000, q = rand() % 2001 - 1000;
			// print({x[0] * p + y[0] * q, x[1] * p + y[1] * q, x[2] * p + y[2] * q});
			if (!check({x[0] * p + y[0] * q, x[1] * p + y[1] * q, x[2] * p + y[2] * q}, {u[0] * p + v[0] * q, u[1] * p + v[1] * q, u[2] * p + v[2] * q})) {
				puts("NO");
				goto aaa;
			}
		}
		puts("YES");
		aaa:;
	}
}
