#include<bits/stdc++.h>
#define int long long
using namespace std;
struct e{
    int o, x, y, z;
};
vector<e> pp;
priority_queue<int> w[65][65];
int T, n, d, d1, d2, flag, a[200005], b[200005], c[200005], l[65], r[65], f[65], g[65], h[65][65], p[65][65], q[65][65];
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
        pp.clear();
        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
            d = d + a[i];
        }
        if (n == 1)
        {
            cout << "Yes\n";
            continue;
        }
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
        for (int i = 1; i <= n; i++)
        {
        	if (a[i] % d != 0)
			{
				flag = 1;
				break;
			} 
			a[i] /= d;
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
            if (b[i] > d1 || c[i] > d2)
            {
                flag = 1;
                break;
            }
        	h[b[i]][c[i]]++;
        	w[b[i]][c[i]].push(i);
        }
        if (flag == 1)
        {
            cout << "No\n";
            continue;
        }
        l[d2] = 1;
        for (int i = d1; i >= 1; i--)
        {
        	memset(f, 0, sizeof(f));
        	memset(g, 0, sizeof(g));
        	for (int j = 1; j <= d2; j++)
        	{
        		int x = h[i][j - 1] + f[j - 1] - l[j - 1];
        		f[j] = max(0ll, (x + 2) / 3);
        		if (f[j] > n)
        		{
        			break;
				}
			}
        	for (int j = d2; j >= 0; j--)
        	{
        		int x = l[j] + (j < d2 ? 3 * f[j + 1] : 0);
        		if (x < h[i][j] + f[j])
        		{
        			flag = 1;
        			break;
				}
				int y = x - h[i][j] - f[j];
				if (y > n)
				{
					flag = 1;
					break;
				}
				p[i][j] = y;
				q[i][j] = f[j];
				r[j] = 2 * y;
			}
			if (flag)
			{
				break;
			}
			for (int j = 0; j <= d2; j++)
			{
				l[j] = r[j];
			}
		}
        if (flag == 1)
        {
            cout << "No\n";
            continue;
        }
        int z = 0; 
        for (int i = d2; i >= 0; i--)
        {
        	int x = l[i] + 3 * z;
        	if (x < h[0][i])
        	{
        		flag = 1;
        		break;
			}
			int y = x - h[0][i];
			if (y > n)
			{
				flag = 0;
				break;
			}
			q[0][i] = y;
			z = y;
		}
        if (z != 0)
        {
        	flag = 1;
        }
        if (flag == 1)
        {
            cout << "No\n";
            continue;
        }
        for (int i = 0; i < d1 + d2; i++)
        {
        	for (int j = 0; j <= d1; j++)
        	{
        		int k = i - j;
        		if (k < 0 || k > d2)
        		{
        			continue;
				}
				int x = (i + 1 <= d1 ? p[i + 1][j] : 0), y = (j +1 <= d2 ? q[i][j + 1] : 0);
				int xx, yy, zz;
				for (int l = 0; l < x; l++)
				{
					xx = w[i][j].top();
					w[i][j].pop();
					yy = w[i][j].top();
					w[i][j].pop();
					pp.push_back({2, yy, xx, 0});
					w[j + 1][k].push(yy);
				}
				for (int l = 0; l < y; l++)
				{
					xx = w[i][j].top();
					w[i][j].pop();
					yy = w[i][j].top();
					w[i][j].pop();
					zz = w[i][j].top();
					w[i][j].pop();
					pp.push_back({3, zz, yy, xx});
					w[j][k + 1].push(zz);
				}
			}
		}
        cout << "Yes\n" << pp.size() << "\n";
        for (int i = 0; i < pp.size(); i++)
        {
            cout << pp[i].o << " " << pp[i].x << " " << pp[i].y;
            if (pp[i].o == 3)
            {
                cout << " " << pp[i].z;
            }
            cout << "\n";
        }
    }
    return 0;
}