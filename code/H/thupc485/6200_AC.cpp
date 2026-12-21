#include <bits/stdc++.h>

typedef long long int64;

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	
	int T;
	std::cin >> T;
	while (T--)
	{
		int N;
		std::cin >> N;
		std::vector<int> A(N + 1);
		for (int i = 1; i <= N; ++i)
			std::cin >> A[i];
		
		int ecnt = 0;
		std::vector<std::vector<int>> to(N + 1);
		
		for (int i = 1; i < N; ++i)
		{
			int v, w;
			std::cin >> v >> w;
			to[v].push_back(w);
			to[w].push_back(v);
		}
		
		std::vector<int64> dp(N + 1, 0);
		int64 Ans = 0;
		
		auto dfs = [&](auto &&self, int v, int p) -> void
		{
			int64 max = std::abs(A[v]);
			Ans = std::max(Ans, std::abs<int64>(A[v]));
			for (auto t : to[v])
				if (t != p)
				{
					self(self, t, v);
					int64 r = std::abs(A[v] - A[t]) + dp[t];
					Ans = std::max(Ans, (max + r) / 2);
					max = std::max(max, r);
				}
			dp[v] = max;
		};
		dfs(dfs, 1, 0);
		
		std::cout << Ans << '\n';
	}
	
	return 0;
}

/*
7

1
-3

3
2 -1 2
1 2
2 3

4
0 1 1 1
1 2
1 3
1 4

5
2 -1 0 2 1
1 2
1 3
3 4
3 5

2
-2 3
1 2

4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4

4
0 0 0 0
1 2
1 3
1 4

3
5
2
5
5
4000000000
0

*/