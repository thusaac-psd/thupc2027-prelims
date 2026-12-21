#include<bits/stdc++.h>
using namespace std;
#define int long long

const int cr = 26;
int ca[cr], cb[cr];

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T; cin >> T;
	while (T--)
	{
		string a, b; cin >> a >> b;
		for (int i = 0; i < cr; i++) ca[i] = cb[i] = 0;
		for (int i = 0; i < a.size(); i++) ca[a[i] - 'a']++;
		for (int i = 0; i < b.size(); i++) cb[b[i] - 'a']++;
		bool secc = true;
		for (int i = 0; i < cr; i++) secc &= (ca[i] & 1) == (cb[i] & 1);
		cout << (secc ? 1 : 0);
	}
	cout << '\n';
	return 0;
}
