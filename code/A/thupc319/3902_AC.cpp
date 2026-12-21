#include <bits/stdc++.h>
using namespace std;
#define int int
#define ll long long
#define usd unsigned
#define el putchar('\n')
#define lowbit(x) (x & (-x))
#define AC return 
#define AK return 0
#define YS cout << "YES"
#define NO cout << "NO"
#define Ys cout << "Yes"
#define No cout << "No"
#define ys cout << "yes"
#define no cout << "no"
#define ls(i) ch[i][0]
#define rs(i) ch[i][1]
#define debug(num) cerr << #num << ' ' << num << '\n'
#define void inline void
#define il inline
#define Mod(x) (((x) % mod + mod) % mod)
#define pii pair <int, int>
#define pll pair <ll, ll>
il char gc() { char c; while((c = getchar()) <= ' ') ; return c; }
il int rd() {
	char c; int x, f = 1;
	while(!isdigit(c = getchar())) if(c == '-') f *= -1;
	x = c ^ 48;
	while(isdigit(c = getchar())) x = (x << 3) + (x << 1) + (c ^ 48);
	return x * f;
}
void ACehomoxue();
signed main() {
	srand(time(0));
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	int t = 1;
	t = rd();
	while(t--) ACehomoxue();
    el;
	AK;
}
const int mod = 998244353, maxn = + 18;

string s, t;
int bs[26], bt[26];

void ACehomoxue() {
	cin >> s >> t;
    if((s.length() - t.length()) & 1) { putchar('0'); AC; }
    memset(bs, 0, sizeof(bs));
    memset(bt, 0, sizeof(bt));
    for(char c : s) bs[c - 'a'] ^= 1;
    for(char c : t) bt[c - 'a'] ^= 1;
    for(int i = 0; i < 26; i++) if(bs[i] != bt[i]) { putchar('0'); AC; }
    putchar('1');
}
