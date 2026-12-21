#include <bits/stdc++.h>
#define ll long long
#define ud unsigned
#define ull ud ll
#define db double
#define fr(x)                      \
	freopen(#x ".in", "r", stdin); \
	freopen(#x ".out", "w", stdout)
using namespace std;
const ud MAX = 2.1e5;
/*
顺序无关
用map存储
若最小值数量为1无解
最小值的首要目的是使次小值>=2，若无法满足则无解
注意到最终值一定由若干条链构成
单独抽出一条链可以发现其值满足相邻两个值为2/3倍关系
可以对最终值和每一个值分解因数来获取每一条链的方案
分解质因数后很显然只有2和3的数量是重要的，其余质因子若全部相同则忽略，否则无解
猜测方案数不会太大
或许可以采用类似dp的方法
计算每一个值能有的数量
这样或许可以判断是否有解
或许树上网络流？
当有6个时拆成2个3和3个2是不影响的
所以选择若奇数则剥离一个3剩余全2，若偶数则全2
*/
struct op
{
	ud d, a, b, c;
};
ud t, n;
ull a[MAX];
ull s;
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--)
	{
		s = 0;
		cin >> n;
		for (ud i = 1; i <= n; ++i)
		{
			cin >> a[i];
			s += a[i];
		}
		map<ull, vector<ud>> mp;
		bool res = 1;
		for (ud i = 1; i <= n; ++i)
		{
			if (s % a[i])
			{
				res = 0;
				continue;
			}
			ull x = s / a[i];
			while (x % 2 == 0)
				x /= 2;
			while (x % 3 == 0)
				x /= 3;
			if (x != 1)
				res = 0;
			mp[a[i]].emplace_back(i);
		}
		if (!res)
		{
			cout << "No\n";
			continue;
		}
		vector<op> ans;
		for (auto i = mp.begin(); i != mp.end(); ++i)
		{
			ull x = i->first;
			auto &v = i->second;
			ud sz = v.size();
			if (x == s)
			{
				if (sz != 1)
				{
					res = 0;
				}
				continue;
			}
			if (sz == 1)
			{
				res = 0;
				break;
			}
			sort(v.begin(), v.end());
			ud p = 0;
			if (sz & 1)
			{
				ud a = v[p++], b = v[p++], c = v[p++];
				ans.emplace_back(op{3, a, b, c});
				mp[x * 3].emplace_back(a);
			}
			while (p < sz)
			{
				ud a = v[p++], b = v[p++];
				ans.emplace_back(op{2, a, b, 0});
				mp[x * 2].emplace_back(a);
			}
		}
		if (!res)
		{
			cout << "No\n";
			continue;
		}
		cout << "Yes\n";
		cout << ans.size() << '\n';
		for (auto &i : ans)
		{
			cout << i.d << ' ' << i.a << ' ' << i.b;
			if (i.d == 3)
				cout << ' ' << i.c;
			cout << '\n';
		}
	}
}