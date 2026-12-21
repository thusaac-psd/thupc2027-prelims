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

void chk()
{
	for(int i = 0;i < ans.size();i++)
	{
		int ps = n, val = a[ans[i].pos[0]];
		for(int j = 0;j < ans[i].cnt;j++)
		{
			assert(ans[i].pos[j] > 0);
			if(a[ans[i].pos[j]] != val)assert(0);
			a[ans[i].pos[j]] = 0;
			ps = min(ps, ans[i].pos[j]);
		}
		a[ps] = val * ans[i].cnt;
	}
	return;
}

void clean()
{
	for(int i = 0;i < val.size();i++)
	{
		while(!pos[i + 1].empty())pos[i + 1].pop();
	}
	rk.clear();
	val.clear();
	tot.clear();
	sum = d = tot2 = tot3 = 0;
	ans.clear();
	return;
}

signed main()
{
	int T;
	cin >> T;
	while(T--)
	{
//		cerr << T << '\n';
		bool ok = 1;
		cin >> n;
		for(int i = 1;i <= n;i++)cin >> a[i], sum += a[i];
		int gd = sum;
		for(int i = 1;i <= n;i++)gd = __gcd(gd, a[i]);
		sum /= gd;
		for(int i = 1;i <= n;i++)a[i] /= gd;
		d = sum;
		while(d % 3 == 0)d /= 3, tot3++;
		while(d % 2 == 0)d /= 2, tot2++;
		for(int i = 1;i <= n;i++)
		{
			if(a[i] % d)ok = 0;
			a[i] /= d;
		}
		if(!ok)
		{
			cout << "No\n";
			clean();
			continue;
		}
		sum /= d;
		for(int i = 0, j = 1;i <= tot2;i++, j *= 2)
		{
			for(int k = 0, l = 1;k <= tot3;k++, l *= 3)
			{
				val.push_back(j * l), tot.push_back(0);
			}
		}
		tot.push_back(0);
//		sort(val.begin(), val.end());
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
		if(!ok)
		{
			cout << "No\n";
			clean();
			continue;
		}
		for(int i = 0;i < tot2;i++)
		{
			for(int k = tot3;k >= 0;k--)
			{
				int id = i * (tot3 + 1) + k + 1, need = 0;
//				cout << id << ' ' << tot[id] << '\n';
				if(tot[id] % 2)
				{
					need = 3;
					tot[id]++;
					stack <int> st;
					for(int l = k - 1;l >= 0;l--)
					{
						st.push(need);
						need -= min(need, tot[i * (tot3 + 1) + l + 1]);
						need *= 3;
						if(!need)
						{
							for(int j = l;j < k;j++)
							{
								for(int w = 1;w <= st.top() / 3;w++)
								{
									merge(i * (tot3 + 1) + j + 1, 3);
								}
								st.pop();
							}
							break;
						}
					}
					if(need)
					{
						ok = 0;
						break;
					}
				}
				int w = tot[id];
				for(int j = 1;j <= w / 2;j++)merge(id, 2);
				
//				for(int i = 0;i < val.size();i++)
//				{
//					cout << val[i] << ' ' << tot[i + 1] << ' ';
//					queue <int> p = pos[i + 1];
//					for(int j = 0;j < tot[i + 1];j++)
//					{
//						cout << p.front() << ' ';
//						p.pop();
//					}
//					cout << "\n";
//				}
			}
			if(!ok)break;
		}
		if(!ok)
		{
			cout << "No\n";
			clean();
			continue;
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
		for(int i = 0;i < tot3;i++)
		{
			int id = tot2 * (tot3 + 1) + i + 1;
//			cout << id << ' ' << tot[id] << '\n';
			int w = tot[id];
			for(int j = 1;j <= w / 3;j++)merge(id, 3);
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
			chk();
		}
		else cout << "No\n";
		clean();
	}
	return 0;
}
