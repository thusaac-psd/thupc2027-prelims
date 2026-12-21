#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
struct node
{
	ll x; int id;
	void read(int t)
	{
		scanf("%lld" , &x);
		id = t;
	}
	bool operator < (const node &y) const
	{
		if (x != y.x) return x > y.x;
		return id < y.id;
	}
} a[200005] , b[200005];
vector<int> ans[200005];
void solve()
{
	int n; scanf("%d" , &n);
	ll s = 0;
	for (int i = 1; i <= n; i++) a[i].read(i) , s += a[i].x;
	sort(a + 1 , a + n + 1);
	int k = 0;
	while (n > 1)
	{
		a[n + 1].x = a[n + 2].x = -1;
		int m = 0;
		ll t = s;
		for (int i = 1; i <= n; i++)
		{
			if (a[i].x != a[i - 1].x)
			{
				for (int j = i - 1; j >= 1 && a[j].x == a[i - 1].x; j--) t -= a[j].x;
			}
			if (a[i + 1].x == a[i].x && a[i + 2].x == a[i].x && !(t % (a[i].x * 3)))
			{
				ans[++ k].clear();
				ans[k].push_back(a[i].id);
				ans[k].push_back(a[i + 1].id);
				ans[k].push_back(a[i + 2].id);
				b[++ m] = {a[i].x * 3 , a[i].id};
				i += 2;
			}
			else if (a[i + 1].x == a[i].x && !(t % (a[i].x * 2)))
			{
				ans[++ k].clear();
				ans[k].push_back(a[i].id);
				ans[k].push_back(a[i + 1].id);
				b[++ m] = {a[i].x * 2 , a[i].id};
				i ++;
			}
			else b[++ m] = a[i];
		}
		if (m == n) break;
		copy(b + 1 , b + m + 1 , a + 1); 
		n = m;
		sort(a + 1 , a + n + 1);
	}
	if (n == 1)
	{
		printf("Yes\n");
		printf("%d\n" , k);
		for (int i = 1; i <= k; i++)
		{
			printf("%d " , ans[i].size());
			for (int j : ans[i]) printf("%d " , j);
			printf("\n");
		}
	}
	else printf("No\n");
}
int main()
{
	int t; cin >> t;
	while (t --) solve();
	return 0;
}