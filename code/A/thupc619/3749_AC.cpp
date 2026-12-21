#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 505,M = 1000000007;
int T,book[N],book1[N];
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> T;
	while (T--)
	{
		string a,b;
		cin >> a >> b;
		for (char i: a) book[i-'a']++;
		for (char i: b) book1[i-'a']++;
		bool tmp = 0;
		for (int i = 0; i < 26; i++)
			if (book[i]-book1[i]&1) tmp = 1;
		if (tmp) cout << 0;
		else cout << 1;
		for (int i = 0; i < 26; i++) book[i] = book1[i] = 0;
	}
	return 0;
}