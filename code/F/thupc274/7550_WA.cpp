#include <bits/stdc++.h>
using namespace std;
int T, n, maxx, maxy, ans[200005][5], cnt;
long long a[2000005], res, sum;
queue<int> cur[105][105];
priority_queue<long long, vector<long long>, greater<long long> > pq;
void merge2(int x, int y)
{
	ans[++cnt][0] = 2;
	ans[cnt][1] = cur[x][y].front();
	cur[x][y].pop();
	ans[cnt][2] = cur[x][y].front();
	cur[x][y].pop();
	a[ans[cnt][1]] *= 2;
	cur[x + 1][y].push(ans[cnt][1]);
	if (cur[x + 1][y].size() == 1)
	{
		pq.push(a[ans[cnt][1]]);
	}
}
void merge3(int x, int y)
{
	ans[++cnt][0] = 3;
	ans[cnt][1] = cur[x][y].front();
	cur[x][y].pop();
	ans[cnt][2] = cur[x][y].front();
	cur[x][y].pop();
	ans[cnt][3] = cur[x][y].front();
	cur[x][y].pop();
	a[ans[cnt][1]] *= 3;
	cur[x][y + 1].push(ans[cnt][1]);
	if (cur[x][y + 1].size() == 1)
	{
		pq.push(a[ans[cnt][1]]);
	}
}
void work()
{
	scanf("%d", &n);
	for (int i = 0; i <= 70; i++)
		for (int j = 0; j <= 40; j++)
			while (cur[i][j].size())
				cur[i][j].pop();
	while (pq.size()) pq.pop();
	sum = 0;
	for (int i = 1; i <= n; i++)
	{
		scanf("%lld", a + i);
		sum += a[i];
		long long aa = a[i];
		int x = 0, y = 0;
		while (aa % 2 == 0) x++, aa /= 2;
		while (aa % 3 == 0) y++, aa /= 3;
		a[i] /= aa;
		cur[x][y].push(i);
		if (cur[x][y].size() == 1)
		{
			pq.push(a[i]);
		}
		if (i == 1) res = aa;
		else if (res != aa) res = -1;
	}
	if (res == -1)
	{
		printf("No\n");
		return;
	}
	sum /= res;
	long long sum2 = sum;
	maxx = maxy = 0;
	while (sum2 % 2 == 0) maxx++, sum2 /= 2;
	while (sum2 % 3 == 0) maxy++, sum2 /= 3;
	if (sum2 != 1)
	{
		printf("No\n");
		return;
	}
	cnt = 0;
	while (pq.size())
	{
		long long aa = pq.top();
		if (aa == sum) break;
		pq.pop();
		int x = 0, y = 0;
		while (aa % 2 == 0) x++, aa /= 2;
		while (aa % 3 == 0) y++, aa /= 3;
		if (cur[x][y].size() % 6 == 1)
		{
			printf("No\n");
			return;
		}
		if (cur[x][y].size() % 6 == 2)
		{
			if (x == maxx)
			{
				printf("No\n");
				return;
			}
			merge2(x, y);
		}
		else if (cur[x][y].size() % 6 == 3)
		{
			if (y == maxy)
			{
				printf("No\n");
				return;
			}
			merge3(x, y);
		}
		else if (cur[x][y].size() % 6 == 4)
		{
			if (x == maxx)
			{
				printf("No\n");
				return;
			}
			merge2(x, y);
			merge2(x, y);
		}
		else if (cur[x][y].size() % 6 == 5)
		{
			if (x == maxx || y == maxy)
			{
				printf("No\n");
				return;
			}
			merge2(x, y);
			merge3(x, y);
		}
		if (x != maxx)
		{
			while (cur[x][y].size()) merge2(x, y);
		}
		else
		{
			while (cur[x][y].size()) merge3(x, y);
		}
	}
	printf("Yes\n");
	for (int i = 1; i <= cnt; i++)
	{
		printf("%d", ans[i][0]);
		for (int j = 1; j <= ans[i][0]; j++) printf(" %d", ans[i][j]);
		printf("\n");
	}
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
    return 0;
}