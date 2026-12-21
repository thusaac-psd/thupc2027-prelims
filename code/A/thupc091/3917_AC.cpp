// Copyright 2026 (C) Gary0
// All rights reserved
#define debug
#include <bits/stdc++.h>
#define inf 0x3f3f3f3f
using namespace std;
using LL = long long;

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int t;
	cin >> t;
	while (t--)
	{
		string a, b;
		cin >> a >> b;
		bool c[26] = {};
		for (auto i : a) c[i - 'a'] = !c[i - 'a'];
		for (auto i : b) c[i - 'a'] = !c[i - 'a'];
		bool ans = 1;
		for (int i = 0; i < 26; i++) ans &= !c[i];
		cout << ans;
	}
	return 0;
}