#include<bits/stdc++.h>
#define int long long
using namespace std;
struct e{
	int o, x, y, z;
};
vector<e> p;
priority_queue<int> h[65][65];
int T, n, d, d1, d2, flag, a[200005], b[200005], c[200005];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while (T--)
	{
		cin >> n;
		d = 0;
		d1 = 0;
		d2 = 0;
		flag = 0;
		p.clear();
		for (int i = 0; i <= 60; i++)
		{
			for (int j = 0; j <= 60; j++)
			{
				while (h[i][j].size())
				{
					h[i][j].pop();
				}
			}
		}
		for (int i = 1; i <= n; i++)
		{
			cin >> a[i];
			d = d + a[i];
			b[i] = 0;
			c[i] = 0;
			while (a[i] % 2 == 0)
			{
				a[i] /= 2;
				b[i]++;
			}
			while (a[i] % 3 == 0)
			{
				a[i] /= 3;
				c[i]++;
			}
			h[b[i]][c[i]].push(i);
			if (i != 1 && a[i] != a[i - 1])
			{
				flag = 1;
				break;
			}
		}
		if (flag == 1)
		{
			cout << "No\n";
			continue;
		}
		if (d % a[1] != 0)
		{
			cout << "No\n";
			continue;
		}
		d = d / a[1];
		while (d % 2 == 0)
		{
			d /= 2;
			d1++;
		}
		while (d % 3 == 0)
		{
			d /= 3;
			d2++;
		}
		if (d != 1)
		{
			cout << "No\n";
			continue;
		}
		for (int j = 0; j <= 60; j++)
		{
			for (int i = 0; i <= 60; i++)
			{
				int x, y, z;
				if (h[i][j].size() >= 3 && h[i][j].size() % 2 == 1)
				{
					x = h[i][j].top();
					h[i][j].pop();
					y = h[i][j].top();
					h[i][j].pop();
					z = h[i][j].top();
					h[i][j].pop();
					p.push_back({3, z, y, x});
					h[i][j + 1].push(z);
				}
				while (h[i][j].size() >= 2)
				{
					x = h[i][j].top();
					h[i][j].pop();
					y = h[i][j].top();
					h[i][j].pop();
					p.push_back({2, y, x, 0});
					h[i + 1][j].push(y);
				}
			}
		}
		if (flag)
		{
			cout << "No\n";
			continue;
		}
		for (int i = 0; i <= 60; i++)
		{
			for (int j = 0; j <= 60; j++)
			{
				if (i != d1 && j != d2 && h[i][j].size() != 0 || i == d1 && j == d2 && h[i][j].size() != 1)
				{
					flag = 1;
					break;
				}
			}
			if (flag)
			{
				break;
			}
		}
		if (flag)
		{
			cout << "No\n";
			continue;
		}
		cout << "Yes\n";
		for (int i = 0; i < p.size(); i++)
		{
			cout << p[i].o << " " << p[i].x << " " << p[i].y;
			if (p[i].o == 3)
			{
				cout << " " << p[i].z;
			}
			cout << "\n";
		}
	}
	return 0;
}
