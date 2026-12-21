#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define fi first
#define se second
#define mp(x, y) make_pair((x), (y))
#define pp pop_back
#define pb push_back
#define eb emplace_back
#define sz(x) (int)x.size()
#define bk(x) x.back()
#define all(x) x.begin(), x.end()

const int N = 1e6 + 5;
const int S = 26;

int n, m;
char a[N], b[N];

int cnt[S] = {0};

void slv() {
	scanf("%s", a), n = strlen(a);
	scanf("%s", b), m = strlen(b);
	for (int i = 0; i < S; i++) cnt[i] = 0;
	for (int i = 0; i < n; i++) cnt[a[i] - 'a'] ^= 1;
	for (int i = 0; i < m; i++) cnt[b[i] - 'a'] ^= 1;
	for (int i = 0; i < S; i++) 
		if (cnt[i]) {
			putchar('0');
			return;
		}
	putchar('1');
}

int main() {
	int T;
	scanf("%d", &T);
	while (T--) slv(); 
	return 0;
}
/*

*/