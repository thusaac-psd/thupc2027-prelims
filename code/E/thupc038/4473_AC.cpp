#include <iostream>
#include <cstdio>
using namespace std;

int n;
char s[100010];

int main()
{
	scanf("%d",&n);
	printf("%d\n",(n + 1) / 2);
	for (int i = 1;i * 2 <= n + 1;i ++) printf("%d %d\n",i,i + (n - 1) / 2);
	fflush(stdout);
	scanf("%s",s + 1);
	int ans = 0;
	bool fl = false;
	for (int i = 1;i <= (n + 1) / 2;i ++)
	{
		if (s[i] == '1' && !fl) fl = true,ans = i + (n - 1) / 2;
		else if (s[i] == '0' && fl) fl = false,ans = i - 1;
	}
	if (!ans) ans = n;
	printf("%d\n",ans);
	fflush(stdout);
}