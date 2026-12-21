#include <bits/stdc++.h>
#define int long long
using namespace std;

inline int read()
{
	register int x = 0, f = 1;
	register char c = getchar();
	while(c < '0' || c > '9'){if(c == '-')f = -1;c = getchar();}
	while(c <= '9' && c >= '0'){x = x * 10 + c - '0';c = getchar();}
	return x * f;
}

inline void _write(int x){if(x)_write(x / 10), putchar(x % 10 + '0');return;}

inline void write(int x){if(!x)putchar('0');if(x < 0)putchar('-');_write(x > 0 ? x : -x);return;}

int n, a[200010], sum, d, tot2, tot3;

vector <int> val, tot;

queue <int> pos[1010];

map <int, int> rk;

struct op
{
	int cnt, pos[3];
};

vector <op> ans;

void merge(int v, int cnt)
{
//	cout << "merge : " << val[v - 1] << ' ' << cnt << '\n';
//	cout << cnt << ' ';
	op cur = {cnt, 0, 0, 0};
	int ps = n;
	for(int i = 0;i < cnt;i++)
	{
		ps = min(ps, pos[v].front());
//		cout << pos[v].front() << ' ';
		cur.pos[i] = pos[v].front();
		pos[v].pop();
		tot[v]--;
	}
//	cout << "\n";
	ans.push_back(cur);
	pos[rk[val[v - 1] * cnt]].push(ps), tot[rk[val[v - 1] * cnt]]++;
	return;
}


signed main()
{
	int T;
	cin >> T;
	while(T--)
	{
		bool ok = 1;
		cin >> n;
		for(int i = 1;i <= n;i++)cin >> a[i], sum += a[i];
		d = sum;
		while(d % 3 == 0)d /= 3, tot3++;
		while(d % 2 == 0)d /= 2, tot2++;
		for(int i = 1;i <= n;i++)
		{
			if(a[i] % d)ok = 0;
			a[i] /= d;
		}
		sum /= d;
		for(int i = 0, j = 1;i <= tot2;i++, j *= 2)
		{
			for(int k = 0, l = 1;k <= tot3;k++, l *= 3)
			{
				val.push_back(j * l), tot.push_back(0);
			}
		}
		sort(val.begin(), val.end());
//		cout << sum << ' ' << d << ' ' << tot2 << ' ' << tot3 << '\n';
		for(int i = 0;i < val.size();i++)
		{
			rk[val[i]] = i + 1;
//			cout << val[i] << ' ';
		}
//		cout << "\n";
//		return 0;
		for(int i = 1;i <= n;i++)
		{
			if(!rk[a[i]])
			{
				ok = 0;
				break;
			}
			tot[rk[a[i]]]++;
			pos[rk[a[i]]].push(i);
		}
//		for(int i = 0;i < val.size();i++)
//		{
//			cout << val[i] << ' ' << tot[i + 1] << ' ';
//			queue <int> p = pos[i + 1];
//			for(int j = 0;j < tot[i + 1];j++)
//			{
//				cout << p.front() << ' ';
//				p.pop();
//			}
//			cout << "\n";
//		}
//		return 0;
		for(int i = 1;i < val.size();i++)
		{
			if(tot[i] == 1)
			{
				ok = 0;
				break;
			}
			if(tot[i] % 6 == 2 || tot[i] % 6 == 4 || tot[i] % 6 == 5 || tot[i] % 6 == 1)
			{
				merge(i, 2);
			}
			if(tot[i] % 6 == 3 || tot[i] % 6 == 5 || tot[i] % 6 == 1)
			{
				merge(i, 3);
			}
			if(tot[i] % 6 == 4 || tot[i] % 6 == 1)
			{
				merge(i, 2);
			}
			if(tot[i] % 6 == 1)tot[i] -= 6;
			for(int j = 1;j <= tot[i] / 6;j++)
			{
				if(tot[rk[val[i] * 2]] == 1)
				{
					merge(i, 2);
					merge(i, 2);
					merge(i, 2);
				}
				else
				{
					merge(i, 3);
					merge(i, 3);
				}
			}
//			for(int i = 0;i < val.size();i++)
//			{
//				cout << val[i] << ' ' << tot[i + 1] << ' ';
//				queue <int> p = pos[i + 1];
//				for(int j = 0;j < tot[i + 1];j++)
//				{
//					cout << p.front() << ' ';
//					p.pop();
//				}
//				cout << "\n";
//			}
		}
		for(int i = 0;i < val.size();i++)
		{
			while(!pos[i + 1].empty())pos[i + 1].pop();
		}
		rk.clear();
		val.clear();
		tot.clear();
		sum = d = tot2 = tot3 = 0;
		if(ok)
		{
			cout << "Yes\n";
			cout << ans.size() << '\n';
			for(int i = 0;i < ans.size();i++)
			{
				cout << ans[i].cnt << ' ';
				for(int j = 0;j < ans[i].cnt;j++)
				{
					cout << ans[i].pos[j] << ' ';
				}
				cout << "\n";
			}
		}
		else cout << "No\n";
		ans.clear();
	}
	return 0;
}
