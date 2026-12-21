#include<cstdio>
#include<algorithm>
using namespace std;

int n, l, r, d;

int main()
{
	scanf("%d", &n);
	printf("%d\n", (n + 1) / 2);
	for(int i = 1; i <= n; i += 2)
		printf("%d %d\n", max(i, 2), min(n, i + 2));
	fflush(stdout);
	l = n + 1;
	r = 1;
	for(int i = 1; i <= n; i += 2)
	{
		scanf("%01d", &d);
		if(d)
		{
			l = min(l, i);
			r = max(r, i);
		}
	}
	if(l > r) printf("1\n");
	else if(l == r) printf("%d\n", l + 1);
	else printf("%d", r);
	return 0;
}