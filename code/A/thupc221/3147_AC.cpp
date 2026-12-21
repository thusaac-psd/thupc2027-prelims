#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int, int>
#define eb emplace_back
#define mp make_pair
using namespace std;

static const int N = 5e5;
static const int inf = 1e15;
static const double eps = 1e-7;
static const int mod = 998244353;
static const int base = 131;

int n, flg, a[30];
string s, t; 

inline void solve()
{
	cin >> s >> t, flg = 0;
	for(int i = 0; i < 26; ++i) a[i] = 0;
	for(int i = 0; i < (int)s.size(); ++i) ++a[s[i] - 'a'];
	for(int i = 0; i < (int)t.size(); ++i) --a[t[i] - 'a'];
	for(int i = 0; i < 26; ++i) if(a[i] % 2 != 0) flg = 1;
	cout << (!flg);
}

signed main()
{
    ios::sync_with_stdio(false), cin.tie(nullptr);
    int T = 1; cin >> T;
    while (T--) solve();
    return (0 - 0);
}