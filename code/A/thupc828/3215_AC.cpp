#include <stdio.h>
constexpr int N = 1000000;
int T;
char s[N + 5], t[N + 5];
int flag[26];
int main()
{
	scanf("%d", &T);
	while (~--T)
	{
		scanf("%s%s", s, t);
		for (int i = 0; s[i]; ++i)
			flag[s[i] - 'a'] ^= 1;
		for (int i = 0; t[i]; ++i)
			flag[t[i] - 'a'] ^= 1;

		bool ans = true;
		for (int i = 0; i < 26; ++i)
		{
			ans &= flag[i] == 0;
			flag[i] = 0;
		}
		putchar(ans ? '1' : '0');
	}
	putchar('\n');
	return 0;
}