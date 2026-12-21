#include <bits/stdc++.h>

typedef long long int64;

int64 gcd(int64 a, int64 b)
{
	return b ? gcd(b, a % b) : a;
}

std::pair<int, int> gete(int64 x)
{
	int e2 = 0, e3 = 0;
	while (x % 2 == 0)
		x /= 2, ++e2;
	while (x % 3 == 0)
		x /= 3, ++e3;
	if (x != 1)
		return {-1, -1};
	return {e2, e3};
}

void solve()
{
	int N;
	std::cin >> N;
	std::vector<int64> A(N);
	int64 d = 0;
	for (auto &x : A)
		std::cin >> x, d = gcd(d, x);
	int64 sum = 0;
	for (auto &x : A)
		x /= d, sum += x;
	auto [e2, e3] = gete(sum);
	if (e2 == -1)
	{
		std::cout << "No\n";
		return;
	}
	std::vector<std::vector<std::vector<int>>> m(e2 + 1, std::vector<std::vector<int>>(e3 + 1));
	for (int i = 0; i < int(A.size()); ++i)
	{
		auto x = A[i];
		auto [d2, d3] = gete(x);
		if (d2 == -1 || d2 > e2 || d3 > e3)
		{
			std::cout << "No\n";
			return;
		}
		m[d2][d3].push_back(i + 1);
	}
	std::vector<std::vector<int>> now(e3 + 1);
	now[e3].push_back(0);
	std::vector<std::vector<int>> res(1);
			// std::cerr << "!!!! --- " <<  e2 << ' ' << e3 << " -------------" << std::endl;
	for (int i2 = e2; i2 >= 0; --i2)
	{
		std::vector<int> ncnt(e3 + 1, 0);
		std::vector<int> cn(e3 + 1, 0);
		for (int i3 = 0; i3 <= e3; ++i3)
		{
			ncnt[i3] += now[i3].size();
			while (ncnt[i3] < int(m[i2][i3].size()))
			{
				if (i3 == e3)
				{
					std::cout << "No\n";
					return;
				}
				ncnt[i3] += 3, ncnt[i3 + 1] -= 1;
				++cn[i3 + 1];
			}
			// std::cerr << "pre --- " <<  i2 << ' ' << i3 << std::endl;
			// std::cerr << "!!!! --- " << now[i3].size() << " (here " << ncnt[i3] << " + carry " << cn[i3] << ") " << "now " << m[i2][i3].size() << std::endl;
		}
		for (int i3 = e3; i3 >= 0; --i3)
		{
			assert(now[i3].size() == ncnt[i3] + cn[i3]);
			// std::cerr << "!!!! --- " <<  i2 << ' ' << i3 << std::endl;
			// std::cerr << "!!!! --- " << now[i3].size() << " (here " << ncnt[i3] << " + carry " << cn[i3] << ") " << "now " << m[i2][i3].size() << std::endl;
			for (auto x : m[i2][i3])
			{
				assert(now[i3].size() != 0);
				assert(now[i3].back() < int(res.size()));
				res[now[i3].back()] = {1, x};
				now[i3].pop_back();
			}
			for (int c = cn[i3]; c; --c)
			{
				assert(now[i3].size() != 0);
				int id = res.size();
				assert(now[i3].back() < int(res.size()));
				assert(i3 != 0);
				res[now[i3].back()] = {3, id, id + 1, id + 2};
				res.resize(res.size() + 3);
				now[i3].pop_back();
				now[i3 - 1].push_back(id);
				now[i3 - 1].push_back(id + 1);
				now[i3 - 1].push_back(id + 2);
			}
		}
			// std::cerr << "tesgt 1 " << std::endl;
		for (int i3 = e3; i3 >= 0; --i3)
		{
			auto v = now[i3];
			now[i3].clear();
			for (auto x : v)
			{
				int id = res.size();
				res[x] = {2, id, id + 1};
				res.resize(res.size() + 2);
				now[i3].push_back(id);
				now[i3].push_back(id + 1);
			}
		}
			// std::cerr << "tesgt 2 " << std::endl;
		if (int(res.size()) > N * 2)
		{
			std::cout << "No\n";
			return;
		}
	}
	// std::cerr << "!!test res" << std::endl;
	// for (int i = 0; i < res.size(); ++i)
	// {
	// 	for (auto x : res[i])
	// 		std::cerr << x << ' ';
	// 	std::cerr << std::endl;
	// }
	std::vector<int> id(res.size());
	std::vector<std::vector<int>> Ans;
	for (int i = res.size() - 1; i >= 0; --i)
	{
		auto v = res[i];
		if (v[0] == 1)
			id[i] = v[1];
		else if (v[0] == 2)
		{
			id[i] = std::min(id[v[1]], id[v[2]]);
			Ans.push_back({id[v[1]], id[v[2]]});
		}
		else if (v[0] == 3)
		{
			id[i] = std::min({id[v[1]], id[v[2]], id[v[3]]});
			Ans.push_back({id[v[1]], id[v[2]], id[v[3]]});
		}
	}
	std::cout << "Yes\n" << Ans.size() << '\n';
	for (int i = 0; i < int(Ans.size()); ++i)
	{
		std::cout << Ans[i].size();
		for (auto x : Ans[i])
			std::cout << ' ' << x;
		std::cout << '\n';
	}
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	
	int T;
	std::cin >> T;
	while (T--)
	{
		solve();
	}
	
	return 0;
}

/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

1
8
1 1 1 2 2 2 3 6

No
Yes
4
3 1 2 3
3 4 5 6
2 1 7
3 1 4 8


3 1 0
3 1 0



*/