#include<bits/stdc++.h>
#define int long long
using namespace std;
int t , n , a[200005] , cnt , sum , tmp , c2 , c3 , x[105];
vector<int> p[105][105];
map<int , int> mp;
map<int , int>::iterator it;
bool flg;
struct p_
{
	int cnt , a , b , c;
};
vector<p_> ans;
inline int ksm(int a , int b)
{
	int cnt = 1;
	while(b)
	{
		if(b & 1)
		{
			cnt = cnt * a;
		}
		a = a * a;
		b /= 2;
	}
	return cnt;
}
inline bool ns()
{
	int tmpp , cc2 , cc3;
	for(int i = 1 ; i <= n ; i++)
	{
		tmpp = a[i];
		cc2 = cc3 = 0;
		while(tmpp % 2 == 0)
		{
			tmpp /= 2;
			cc2++;
		}
		while(tmpp % 3 == 0)
		{
			tmpp /= 3;
			cc3++;
		}
		if(tmpp != tmp || cc2 > c2 || cc3 > c3)
		{
			return 1;
		}
		p[cc2][cc3].push_back(i);
	}
	return 0;
}
signed main()
{
	ios::sync_with_stdio(0);
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> t;
	while(t--)
	{
		cin >> n;
		cnt = sum = c2 = c3 = 0;
		mp.clear();
		for(int i = 1 ; i <= n ; i++)
		{
			cin >> a[i];
			sum += a[i];
		}
		tmp = sum;
		while(tmp % 2 == 0)
		{
			c2++;
			tmp /= 2;
		}
		while(tmp % 3 == 0)
		{
			c3++;
			tmp /= 3;
		}
		for(int i = 0 ; i <= c2 ; i++)
		{
			for(int j = 0 ; j <= c3 ; j++)
			{
				p[i][j].clear();
			}
		}
		flg = 0;
		ans.clear(); 
		if(ns())
		{
			cout << "No\n";
			continue;
		}
		for(int i = 0 ; i < c2 ; i++)
		{
			for(int j = 0 ; j <= c3 ; j++)
			{
				x[j] = 0;
			}
			for(int j = c3 ; j >= 0 ; j--)
			{
				if(j)
				{
					x[j - 1] = max(0ll , 3 * x[j] - (int)(p[i][j].size()));
					if(x[j - 1] % 2 != (x[j] + (int)(p[i][j].size())) % 2)
					{
						x[j - 1]++;
					}
				}
				else
				{
					if(3 * x[j] - (int)(p[i][j].size()) > 0 || (x[j] + (int)(p[i][j].size())) % 2 > 0)
					{
						flg = 1;
						break;
					}
				}
			}
			if(flg)
			{
				break;
			}
			for(int j = 0 ; j <= c3 ; j++)
			{
				sort(p[i][j].begin() , p[i][j].end()); 
				for(int k = 0 ; k < x[j] * 3 ; k += 3)
				{
					ans.push_back({3 , p[i][j][k] , p[i][j][k + 1] , p[i][j][k + 2]}); 
					p[i][j + 1].push_back(p[i][j][k]);
				}
				for(int k = x[j] * 3 ; k < (int)(p[i][j].size()) ; k += 2)
				{
					ans.push_back({2 , p[i][j][k] , p[i][j][k + 1] , 0});
					p[i + 1][j].push_back(p[i][j][k]);
				}
			}
		}
		if(flg)
		{
			cout << "No\n";
			continue;
		}
		else
		{
			for(int j = 0 ; j < c3 ; j++)
			{
				sort(p[c2][j].begin() , p[c2][j].end()); 
				if((int)(p[c2][j].size()) % 3)
				{
					flg = 1;
					break;
				}
				for(int k = 0 ; k < (int)(p[c2][j].size()) ; k += 3)
				{
					ans.push_back({3 , p[c2][j][k] , p[c2][j][k + 1] , p[c2][j][k + 2]}); 
					p[c2][j + 1].push_back(p[c2][j][k]);
				}
			}
		}
		if(flg || (int)(p[c2][c3].size()) > 1)
		{
			cout << "No\n";
			continue;
		}
		cout << "Yes\n" << ans.size() << '\n';
		for(int i = 0 ; i < ans.size() ; i++)
		{
			cout << ans[i].cnt << ' ' << ans[i].a << ' ' << ans[i].b;
			if(ans[i].cnt == 3)
			{
				cout << ' ' << ans[i].c;
			}
			cout << '\n';
		}
	}
	return 0; 
}