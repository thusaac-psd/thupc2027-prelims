#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pii pair<int, int>
#define ft first
#define sd second
ll read() {
    ll n = 0, f = 1; char c = getchar();
    while (c < '0' || c > '9') f = (c == '-') ? -f : f, c = getchar();
    while (c >= '0' && c <= '9') n = n * 10 + c - '0', c = getchar();
    return n * f;
}
template<class T> inline void chkmn(T &x ,T y) { if (y < x) x = y; }
template<class T> inline void chkmx(T &x ,T y) { if (y > x) x = y; }

const int N = 1e6 + 10;

int n ,m;
char s[N] ,t[N];
int a[N];

void solve() {
	for (int i = 0;i < 26;i++) a[i] = 0;
	scanf("%s%s",s + 1 ,t + 1);
	n = strlen(s + 1); for (int i = 1;i <= n;i++) a[s[i] - 'a']++;
	m = strlen(t + 1); for (int i = 1;i <= m;i++) a[t[i] - 'a']++;
	for (int i = 0;i < 26;i++) if (a[i] & 1) return putchar('0') ,void();
	putchar('1');
}

int main() {
	int T = read();
	while (T--) solve(); 
    return 0;
}
/*
*/