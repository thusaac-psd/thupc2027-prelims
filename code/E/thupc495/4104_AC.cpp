#include<iostream>
#include<cmath>
#include<cstring>
#include<algorithm>
#include<cstdio>
#include<map>
#include<queue>
#include<stack>
#include<string>
#include<vector> 
#include<set> 
#include<bitset> 
#include<unordered_map>
#include<array>
#include<complex>
using namespace std;
#define int long long
#define fi first
#define se second
#define pii pair<int, int>
#define ppc __builtin_popcountll
#define ctz __builtin_ctzll
#define ld double
inline int read() {
	char c = getchar();
	int a = 0, b = 1;
	while(c < '0' || c > '9') b = ((c == '-') ? -1 : b), c = getchar();
	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
	return a * b;
}
const int mod = 998244353ll;
const int inf = 0x3f3f3f3f3f3f3f3f;
int qpow(int a, int b) {
	int ans = 1;
	while(b) {
		if(b & 1) ans = (ans * a) % mod;
		a = (a * a) % mod;
		b >>= 1;
	}
	return ans;
}
bool Mbe;
bool Med;
#define N 1000010
int T, n, m, c[N], d[N];
signed main() {
	fprintf(stderr, "%.3lfMb\n", (&Med - &Mbe) / 1024. / 1024.);
//	freopen("17.in", "r", stdin);
//	freopen("17.out", "w", stdout);
	n = read();
	printf("%lld\n", (n + 1) / 2);
	if(!(n & 1)) {
		vector<pii > vec;
		for(int i = 1; i <= n / 2; i++) {
			printf("%lld %lld\n", i, i + n / 2 - 1);
		}
		fflush(stdout);
		string s; cin >> s; s = ' ' + s;
		int Ans = (s[1] == '0' ? n : n / 2);
		if(s[1] == '0') {
			for(int i = 1; i <= (n) / 2; i++) if(s[i] == '1') {Ans = i + n / 2 - 1; break;}
		} else {
			for(int i = 1; i <= (n) / 2; i++) if(s[i] == '0') {Ans = i - 1; break;}
		}
		printf("%lld\n", Ans);
		fflush(stdout);
	} else {
		vector<pii > vec;
		for(int i = 1; i <= (n + 1) / 2; i++) {
			printf("%lld %lld\n", i, i + n / 2 - 1);
		}
		fflush(stdout);
		string s; cin >> s; s = ' ' + s;
		int Ans = n;
		if(s[1] == '0') {
			for(int i = 1; i <= (n + 1) / 2; i++) if(s[i] == '1') {Ans = i + n / 2 - 1; break;}
		} else {
			for(int i = 1; i <= (n + 1) / 2; i++) if(s[i] == '0') {Ans = i - 1; break;}
		}
		printf("%lld\n", Ans);
		fflush(stdout);
	}
	return 0;
}