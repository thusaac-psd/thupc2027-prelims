#include <bits/stdc++.h>
using namespace std;
int T;
struct node
{
	long long x, y;
	node() {}
	node(long long _x, long long _y):x(_x), y(_y) {}
} p[5], q[5], pp[5], qq[5];
node operator +(node u, node v)
{
	return node(u.x + v.x, u.y + v.y);
}
node operator -(node u, node v)
{
	return node(u.x - v.x, u.y - v.y);
}
node operator *(node u, long long k)
{
	return node(u.x * k, u.y * k);
}
bool operator ==(node u, node v)
{
	return (u.x == v.x) && (u.y == v.y);
}
node operator -(node u)
{
	return node(-u.x, -u.y);
}
bool same(node u, node v)
{
	if (u.x == v.x && u.y == v.y) return true;
	if (u.x == -v.x && u.y == -v.y) return true;
	return false;
}
void work()
{
	for (int i = 1; i <= 3; i++)
	{
		scanf("%lld%lld", &p[i].x, &p[i].y);
	}
	for (int i = 1; i <= 3; i++)
	{
		scanf("%lld%lld", &q[i].x, &q[i].y);
	}
	pp[1] = p[2] - p[1];
	pp[2] = p[3] - p[1];
	pp[3] = p[3] - p[2];
	qq[1] = q[2] - q[1];
	qq[2] = q[3] - q[1];
	qq[3] = q[3] - q[2];
	bool flag = false;
	for (int i = 1; i <= 3; i++)
		if (same(pp[1], qq[i]))
		{
			flag = true;
			if (i != 1)
			{
				int tg = i == 2? 2 : 1;
				q[tg] = q[3] + q[3 - tg] - q[tg];
				swap(qq[1], qq[i]);
				qq[1] = -qq[1];
				qq[i] = -qq[i];
			}
			break;
		}
	if (!flag) {
		printf("No\n");
		return;
	}
	flag = false;
	for (int i = 2; i <= 3; i++)
		if (same(pp[2], qq[i]))
		{
			flag = true;
			if (i != 2)
			{
				q[3] = q[1] + q[2] - q[3];
				swap(qq[2], qq[3]);
				qq[2] = -qq[2];
				qq[3] = -qq[3];
			}
			break;
		}
	if (!flag) {
		printf("No\n");
		return;
	}
	if (!(pp[1] == qq[1] && pp[2] == qq[2] && pp[3] == qq[3])) {
		printf("No\n");
		return;
	}
	qq[1] = q[2] + q[3] - q[1] * 2;
	qq[2] = q[1] + q[3] - q[2] * 2;
	qq[3] = q[1] - p[1];
	long long ansy1 = qq[3].x * qq[1].y - qq[3].y * qq[1].x;
	long long ansy2 = qq[2].x * qq[1].y - qq[2].y * qq[1].x;
	long long ansy;
	if (ansy2 == 0)
	{
		if (ansy1 != 0)
		{
			printf("No\n");
			return;
		}
		ansy = 0;
	}
	else
	{
		if (ansy1 % ansy2 != 0)
		{
			printf("No\n");
			return;
		}
		ansy = ansy1 / ansy2;
	}
	long long ansx1 = qq[3].x - ansy * qq[2].x;
	if (qq[1].x == 0)
	{
		if (ansx1 != 0)
		{
			printf("No\n");
			return;
		}
		else
		{
			printf("Yes\n");
		}
	}
	else
	{
		if (ansx1 % qq[1].x != 0)
		{
			printf("No\n");
			return;
		}
		printf("Yes\n");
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