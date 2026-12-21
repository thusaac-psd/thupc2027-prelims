#include <bits/stdc++.h>
using namespace std;
int T, cnt[26];
char a[1000005], b[1000005];
void work()
{
    scanf("%s%s", a, b);
	for (int i = 0; i < 26; i++) cnt[i] = 0;
	for (int i = 0; a[i]; i++) cnt[a[i] - 'a']++;
	for (int i = 0; b[i]; i++) cnt[b[i] - 'a']--;
	for (int i = 0; i < 26; i++)
		if (cnt[i] % 2 == 1)
		{
			printf("0");
			return;
		}
	printf("1");
}
int main()
{
#ifdef _noname
    freopen("inp.txt", "r", stdin);
    freopen("outp.txt", "w", stdout);
#endif
    scanf("%d", &T);
    while (T--)
        work();
	printf("\n");
    return 0;
}
