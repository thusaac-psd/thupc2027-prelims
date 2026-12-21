#include <bits/stdc++.h>
using namespace std;
#define filename "xxx" 

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3f
#define pii pair<int, int> 
#define all(v) v.begin(), v.end()
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)

template<class T> bool vmax(T &a, T b) { return b > a ? a = b, true : false; }
template<class T> bool vmin(T &a, T b) { return b < a ? a = b, true : false; }
template<class T> void clear(T &x) { T().swap(x); }

const int N = 1e6 + 5;

int n, m;
char a[N], b[N];

int t[26], s[26];

void WaterM() {
	scanf("%s%s", a + 1, b + 1), n = strlen(a + 1), m = strlen(b + 1);
	upw(i, 0, 25) s[i] = t[i] = 0;
	upw(i, 1, n) t[a[i] - 'a'] ^= 1;
	upw(i, 1, m) s[b[i] - 'a'] ^= 1;
	upw(i, 0, 25) if(s[i] != t[i]) return putchar('0'), void();
	putchar('1');
}

signed main() {
	// freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
	signed _ = 1;
	scanf("%d", &_);
	upw(round, 1, _) WaterM();
	return 0;
}


