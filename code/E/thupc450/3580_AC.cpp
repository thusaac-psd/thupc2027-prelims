#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define sz(x) (int)x.size()
#define ppc(x) __builtin_popcount(x)
#define pb push_back
using namespace std;
bool Med;

LL read() {
	LL s = 0, f = 1;
	char ch = getchar();
	while (ch < '0' || ch > '9')
		f = (ch == '-' ? -1 : 1), ch = getchar();
	while (ch >= '0' && ch <= '9')
		s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
	return s * f;
}

template<typename T> void chkmn(T &x, T y) {x = x > y ? y : x;}
template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}

const int mod = 998244353;

int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = (LL)res * a % mod;
		a = (LL)a * a % mod, b >>= 1;
	}
	return res;
}

auto fplus = [](int x, int y) {return x + y < mod ? x + y : x + y - mod;};
auto fminus = [](int x, int y) {return x >= y ? x - y : x + mod - y;};
auto Fplus = [](int &x, int y) {x = fplus(x, y);};
auto Fminus = [](int &x, int y) {x = fminus(x, y);};

#define N 100
int fac[N + 5], inv[N + 5];
void init() {
	fac[0] = 1;
	for (int i = 1; i <= N; i++) fac[i] = (LL)fac[i - 1] * i % mod;
	inv[N] = qpow(fac[N], mod - 2);
	for (int i = N; i; i--) inv[i - 1] = (LL)inv[i] * i % mod;
}
int C(int n, int m) { return n < m ? 0 : (LL)fac[n] * inv[m] % mod * inv[n - m] % mod;}
#undef N

int d[200005];

bool Mst;
signed main() {
    int n = read(), m = (n + 1) / 2;
    cout << m << endl;
    for (int i = 1; i <= m; i++) cout << i << ' ' << n - m - 1 + i << endl;
    string s;
    cin >> s;
    for (int i = 1; i <= m; i++) {
        int l = i, r = n - m + i - 1;
        if (s[i - 1] == '0') d[l]++, d[r + 1]--;
        else d[1]++, d[l]--, d[r + 1]++;
    }
    for (int i = 1; i <= n; i++) {
        d[i] += d[i - 1];
        if (!d[i]) cout << i << endl;
    }
	return 0;
}