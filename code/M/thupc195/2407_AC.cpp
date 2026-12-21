// author: luogu @ OvO_FgSn
// time: 2026.12.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define err() assert(0)
#define debug(x) cerr << "debug: " << #x << " = " << x << endl
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define repp(i, a, b) for (int i = (a); i < (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define perr(i, a, b) for (int i = (a); i > (b); i--)
#define max(a, b) (a > b ? a : b)
#define min(a, b) (a < b ? a : b)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
inline int rd(){
    return rng() & 0x7fffffff;
}
inline int read(){
	int res = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9'){ if (c == '-') f = -1; c = getchar(); }
	while (c >= '0' && c <= '9'){ res = res * 10 + c - '0'; c = getchar(); }
	return res * f;
}

// Define Variables & Structures & Functions & Others Here.


void solve(){
	puts("Mirror");
}
signed main(){
//	freopen(".in", "r", stdin);
//	freopen(".out", "w", stdout);
	int t = 1;
	while (t--) solve();
	return 0;
}
