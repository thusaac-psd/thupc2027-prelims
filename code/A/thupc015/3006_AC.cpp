#include <bits/stdc++.h>
using namespace std;

const int N = 27;
int cnt[N], cnt2[N];

void solve()
{
	memset(cnt, 0, sizeof cnt);
	memset(cnt2, 0, sizeof cnt2);
	string a, b;
	cin >> a >> b;
	for(auto c : a) cnt[c - 'a']++;
	for(auto c : b) cnt2[c - 'a']++;
	
	set<int> s1, s2;
	// int s1 = 0, s2 = 0;
	for(int i = 0; i < 26; i++)
	{
		if((cnt[i] & 1) != (cnt2[i] & 1)) {cout << 0; return;}
	}
	cout << 1;
		// s1 += (cnt[i]& 1), s2 += (cnt2[i] & 1);
	return;
}

int main()
{
	ios :: sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int t; cin >> t;
	while(t--) solve();
	return 0;
}