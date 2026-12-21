#include <bits/stdc++.h>
#include <cassert>
using namespace std;

typedef long long ll;
#define fi first
#define se second
#define sizf(x) ((int)(x).size())
#define printe(...) fprintf(stderr, __VA_ARGS__)

inline ll read(void)
{
	ll x=0,f=1; int ch;
	while (!isdigit(ch=getchar())) if (ch=='-') f=-1;
	for (;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-'0';
	return x*f;
}

int cnta[40], cntb[40];

int main(void)
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int test;
	cin >> test;
	while (test--) {
		string a, b;
		cin >> a >> b;
		memset(cnta, 0, sizeof(cnta));
		memset(cntb, 0, sizeof(cntb));
		for (auto c : a) cnta[c - 'a']++;
		for (auto c : b) cntb[c - 'a']++;
		bool fl = 1;
		for (int i = 0; i < 26; i++) fl &= (cnta[i] & 1) == (cntb[i] & 1);
		putchar(fl + '0');
	}
	puts("");
	return 0;
}