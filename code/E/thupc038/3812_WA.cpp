#include <iostream>
#include <cstdio>
using namespace std;

int n;
char s[100010];

int main()
{
	scanf("%d",&n);
	printf("%d\n",n - 1);
	for (int i = 1;i < n;i ++) printf("%d %d\n",i,i);
	fflush(stdout);
	scanf("%s",s + 1);
	for (int i = 1;i < n;i ++)
	{
		if (s[i] == '1')
		{
			printf("%d\n",i);
			fflush(stdout);
			return 0;
		}
	}
	printf("%d\n",n);
	fflush(stdout);
}