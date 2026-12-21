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
string str;
void solve() {
	string a, b;
	cin >> a >> b;
	for(char i : a) c[i - 'a']++;
	for(char i : b) d[i - 'a']++;
	int flg = 1;
	for(int i = 0; i <= 26; i++) flg &= ((c[i] - d[i]) % 2 == 0), c[i] = d[i] = 0;
	str += char(flg + '0');
}
signed main() {
	fprintf(stderr, "%.3lfMb\n", (&Med - &Mbe) / 1024. / 1024.);
//	freopen("17.in", "r", stdin);
//	freopen("17.out", "w", stdout);
	T = read();
	while(T--) {
		solve();
	}
	cout << str << '\n';
	return 0;
}