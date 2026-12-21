#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
using ll = long long;
inline void read(int l, int r)
{
	cout << l << ' ' << r << endl;
}
int main()
{
	cin.tie(nullptr) -> sync_with_stdio(false);
	int n;
	cin >> n;
	int m = (n + 1) / 2;
	cout << m << endl;
	for(int i = 1; i <= m; i++)
		read(i, i + m - 1);
	string s;
	cin >> s;
	s = "#" + s;
	if(s[1] == '1')
	{
		int u = 1;
		while(u < m && s[u + 1] == '1')
			u++;
		cout << u << endl;
	}
	else
	{
		int u = 1;
		while(u < m && s[u + 1] == '0')
			u++;
		cout << u + m << endl;
	}
	return 0;
}