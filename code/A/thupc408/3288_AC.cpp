#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

const int N = 1000010;

int n, m;
char s[N], t[N];
int cnt[26];

int main()
{
	int T;
	cin >> T;
	while (T -- )
	{
		scanf("%s%s", s + 1, t + 1);
		n = strlen(s + 1), m = strlen(t + 1);
		memset(cnt, 0, sizeof cnt);
		for (int i = 1; i <= n; i ++ ) cnt[s[i] - 'a'] ++ ;
		for (int i = 1; i <= m; i ++ ) cnt[t[i] - 'a'] ++ ;
		bool success = true;
		for (int i = 0; i < 26; i ++ ) success &= (cnt[i] % 2 == 0);
		cout << success;
	}
	
	return 0;
}
