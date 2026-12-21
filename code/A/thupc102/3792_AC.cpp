#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

string a, b;

int c[26];

void Sol()
{
	cin >> a >> b;

	if((a.size() + b.size()) % 2 != 0)return cout << 0, void();

	for(int i(0); i <= 25; ++i)
		c[i] = 0;

	for(char x : a)
		c[x - 'a']++;
	for(char x : b)
		c[x - 'a']++;

	for(int i(0); i <= 25; ++i)
		if(c[i] % 2 != 0)return cout << 0, void();
	cout << 1;
}


int main()
{
	cin.tie(0) -> ios::sync_with_stdio(false);


	int T;
	cin >> T;

	while(T--)Sol();

	return 0;
}