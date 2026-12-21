#include <bits/stdc++.h>

using namespace std;

const int N = 1e6 + 5;
char s[N], t[N];
int cnt[30];

int main()
{
	int T, n, m, i;
	scanf("%d", &T);
	while(T--)
	{
		scanf("%s%s", s + 1, t + 1);
		n = strlen(s + 1);
		m = strlen(t + 1);
		for(i = 0; i < 26; i++)
			cnt[i] = 0;
		for(i = 1; i <= n; i++)
			cnt[s[i] - 'a'] ^= 1;
		for(i = 1; i <= m; i++)
			cnt[t[i] - 'a'] ^= 1;
		for(i = 0; i < 26; i++)
			if(cnt[i])
				break;
		printf("%d", (i == 26));
	}
	printf("\n");
	return 0;
}