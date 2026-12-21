#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>

#define int long long

using namespace std;

const int N = 200010;

int n;
int a[N], cnt1[N], cnt2[N];
vector<int> f[100][100];
int g[100][100], list[100];
int up[100][100], ri[100][100];

signed main()
{
	ios :: sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int T;
	cin >> T;
	while (T -- )
	{
		cin >> n;
		int sum = 0, now = -1;
		bool success = true;
		for (int i = 1; i <= n; i ++ )
		{
			cin >> a[i];
			int x = a[i], y = 1, c1 = 0, c2 = 0;
			while (x % 2 == 0) x /= 2, y *= 2, c1 ++ ;
			while (x % 3 == 0) x /= 3, y *= 3, c2 ++ ;
			if (now == -1) now = x;
			else if (now != x) success = false;
			sum += y;
			cnt1[i] = c1, cnt2[i] = c2;
		}
		int sc1 = 0, sc2 = 0;
		while (sum % 2 == 0) sum /= 2, sc1 ++ ;
		while (sum % 3 == 0) sum /= 3, sc2 ++ ;
		if (sum != 1) success = false;
		if (!success) cout << "No" << '\n';
		else
		{
			vector<vector<int> > ans;
			for (int i = 0; i <= sc1; i ++ )
				for (int j = 0; j <= sc2; j ++ ) 
					f[i][j].clear(), g[i][j] = up[i][j] = ri[i][j] = 0;
			for (int i = 1; i <= n; i ++ )
				f[cnt1[i]][cnt2[i]].push_back(i), g[cnt1[i]][cnt2[i]] ++ ;//cout << cnt1[i] << ' ' << cnt2[i] << '\n';return 0;
			for (int i = 0; i <= sc1; i ++ ) list[i] = 0;
			list[sc1] = 1;
			for (int i = sc2; i >= 0; i -- )
			{
				for (int j = 0; j <= sc1; j ++ )
					if (g[j][i] && list[j])
					{
						int t = min(g[j][i], list[j]);
						list[j] -= t, g[j][i] -= t;
					}
				while (true)
				{
					int minv = 2e9;
					for (int j = sc1; j >= 0; j -- )
						if (g[j][i]) minv = min(minv, j);
					if (minv == 2e9) break;
					bool flag = false;
					for (int j = minv + 1; j <= sc1; j ++ )
					{
						if (list[j])
						{
							list[j - 1] += 2, list[j] -- ;
							up[j - 1][i] ++ ;
							flag = true;
							break;
						}
					}
					if (list[minv])
					{
						int t = min(g[minv][i], list[minv]);
						list[minv] -= t, g[minv][i] -= t;
					}
					if (!flag)
					{
						success = false;
						break;
					}
				}
				if (!success) break;
				for (int j = 0; j <= sc1; j ++ )
				{//cout << i << ' ' << j << ' ' << list[j] << '\n';
					if (i) ri[j][i - 1] += list[j];
					list[j] *= 3;
				}
			}
			if (!success) cout << "No" << '\n';
			else
			{
				cout << "Yes" << '\n';
				for (int i = 0; i <= sc1; i ++ )
					for (int j = 0; j <= sc2; j ++ )
					{//cout << up[i][j] << ' ' << ri[i][j] << ' ' << i << ' ' << j << '\n';
					// continue;
						while (up[i][j] -- )
						{
							int t1 = f[i][j].back(); f[i][j].pop_back();
							int t2 = f[i][j].back(); f[i][j].pop_back();
							f[i + 1][j].push_back(min(t1, t2));
							ans.push_back({2, t1, t2});
						}
						while (ri[i][j] -- )
						{
							int t1 = f[i][j].back(); f[i][j].pop_back();
							int t2 = f[i][j].back(); f[i][j].pop_back();
							int t3 = f[i][j].back(); f[i][j].pop_back();
							f[i][j + 1].push_back(min({t1, t2, t3}));
							ans.push_back({3, t1, t2, t3});
						}
					}
				cout << ans.size() << '\n';
				for (auto t : ans)
				{
					for (auto t2 : t) cout << t2 << ' ';
					cout << '\n';
				}
			}
		}
	}
	
	return 0;
}
