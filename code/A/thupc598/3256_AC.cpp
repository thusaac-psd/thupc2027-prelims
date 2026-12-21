#include<bits/stdc++.h>
using namespace std;
int T, a[26];
int main()
{
	string s1,s2;
	cin >> T;
	for(int i = 0; i < T; i++)
	{
		cin >> s1 >> s2;
		for(int i = 0; i < 26; i++)
			a[i] = 0;
		for(int i = 0; i < s1.size(); i++)
			a[s1[i] - 'a']^=1;
		for(int i = 0; i < s2.size(); i++)
			a[s2[i] - 'a']^=1;
		int flag = 0;
		for(int i = 0; i < 26; i++)
			flag |= a[i];
		cout << 1 - flag;
	}
}