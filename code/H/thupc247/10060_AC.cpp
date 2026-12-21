#include<bits/stdc++.h>
// typedef
using i32 = std::int32_t;
using i64 = std::int64_t;
using i128 = __int128_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using u128 = __uint128_t;
using f32 = float_t;
using f64 = double_t;
using f128 = __float128;
// trans base
template<typename T> T base1_to_base0(T x){ return x - 1; }
template<typename T> T base0_to_base1(T x){ return x + 1; }
//
template<typename T> void let(T(*func)(T), T& x){ x = func(x); }
template<typename T> void check(const T&(*func)(const T&, const T&), T& lhs, T rhs){ lhs = func(lhs, rhs); }
// bitwise
template<typename T> T getbit(T x, i32 b){ return (x >> b) & 1; }

#define multitests

void single_test(i32 test_id){
	i32 n;
	std::cin >> n;
	std::vector<i32> a(n);
	for(auto& x : a){ std::cin >> x; }
	std::vector<std::vector<i32> > adj(n);
	for(i32 i = 0; i < n - 1; i++){
		i32 u, v;
		std::cin >> u >> v;
		--u, --v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	i64 ans = 0;
	std::vector<i64> dp(n);
	auto dfs = [&](auto& self, i32 u, i32 f = -1) -> void {
		std::multiset<i64> S;
		S.insert(std::abs(a[u]));
		S.insert(std::abs(a[u]));
		for(auto v : adj[u]) if(v != f) {
			self(self, v, u);
			S.insert(std::abs(a[u] - a[v]) + dp[v]);
		}
		check(std::max, ans, (*S.rbegin() + *next(S.rbegin())) / 2);
		dp[u] = *S.rbegin();
	};
	dfs(dfs, 0);
	std::cout << ans << "\n";
}

signed main(){
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	
	i32 test_id = 0;
	#ifdef multitests
	i32 T = 1;
	std::cin >> T;
	for(test_id = 0; test_id < T; test_id++)
	#endif
	{
		single_test(test_id);
	}

	return 0;
}