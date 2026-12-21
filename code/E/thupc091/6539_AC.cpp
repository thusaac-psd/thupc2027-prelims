// Copyright 2026 (C) Gary0
// All rights reserved
#define debug
#include <bits/stdc++.h>
#define inf 0x3f3f3f3f
#define bit(n, i) (((n) >> (i)) & 1)
#define bit1(n, i) ((n) | (1 << (i)))
#define bit0(n, i) ((n) & ~(1 << (i)))
using namespace std;
using LL = long long;

int bitlen(int x)
{
	int ans = 0;
	while (x) ans++, x >>= 1;
	return ans;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int n;
	cin >> n;
	int len = 1 << bitlen(n);
	unique_ptr<int[]> a(new int[len]()), g(new int[n + 1]());
	for (int i = 0; i < len; i++) a[i] = i ^ (i >> 1);
	for (int i = 0; i < n - 1; i++)
		if (__builtin_popcount(a[i] ^ a[len - (n - (i + 1))]) <= (n & 1) + 1)
		{
			for (int j = 0; j <= i; j++) g[j] = a[j];
			for (int j = i + 1; j < n; j++) g[j] = a[len - (n - j)];
		}
	int lst = 0;
	unique_ptr<int[]> l(new int[n + 1]());
	vector<pair<pair<int, int>, int>> v;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < 30; j++)
			if (bit(g[i], j) != bit(lst, j))
			{
				if (l[j]) v.push_back({ { l[j], i - 1 }, j }), l[j] = 0;
				else l[j] = i;
			}
		lst = g[i];
	}
	for (int j = 0; j < 30; j++)
		if (bit(lst, j))
			if (l[j]) v.push_back({ { l[j], n - 1 }, j });
	cout << v.size() << "\n";
	for (auto i : v) cout << i.first.first + 1 << " " << i.first.second + 1 << "\n";
	cout << flush;
	string s;
	cin >> s;
	int x = 0;
	for (int i = 0; i < s.size(); i++)
		if (s[i] == '1') x = bit1(x, v[i].second);
	for (int i = 0; i < n; i++)
		if (x == g[i]) { cout << i + 1 << endl; return 0; }
	return 0;
}