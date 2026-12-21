#include <bits/stdc++.h>

using namespace std;

const int N = 1000010;

int main()
{
	int T; cin >> T;
	while (T -- )
	{
		string s, t; cin >> s >> t;
		int a[26] = {0}, b[26] = {0};
		for (int i = 0; i < s.size(); i ++ ) a[s[i] - 'a'] ++ ;
		for (int i = 0; i < t.size(); i ++ ) b[t[i] - 'a'] ++ ;
		bool fl = true;
		for (int i = 0; i < 26; i ++ ) fl &= (a[i] & 1) == (b[i] & 1);
		cout << fl;
	}
	
	return 0;
 } 