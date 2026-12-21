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
template<typename T> T getbit(T x, i128 b){ return (x >> b) & 1; }

#define multitests

struct Node{
	i128 x, y;
	Node operator * (i128 k){
		return {x * k, y * k};
	}
	friend Node operator + (Node u, Node v){
		return {u.x + v.x, u.y + v.y};
	}
	friend Node operator - (Node u, Node v){
		return {u.x - v.x, u.y - v.y};
	}
	friend bool operator == (Node u, Node v){
		return u.x == v.x and u.y == v.y;
	}
};

i128 exgcd(i128 a, i128 b, i128 &x, i128 &y) {
		if (b == 0) {
				x = 1;
				y = 0;
				return a;
		}
		i128 g = exgcd(b, a % b, y, x);
		y -= a / b * x;
		return g;
}

std::pair<i128, i128> exgcd(i128 a, i128 b){
	i128 x, y;
	exgcd(a, b, x, y);
	if(a * x + b * y == -1){ x = -x, y = -y; }
	return {x, y};
}

void single_test(i128 test_id){
	std::array<Node, 3> from, to;
	for(auto& [x, y] : from){ i32 _x, _y; std::cin >> _x >> _y; x = _x, y = _y; }
	for(auto& [x, y] : to){ i32 _x, _y; std::cin >> _x >> _y; x = _x, y = _y; }

	Node center = from[0];
	for(auto& [x, y] : from){ x -= center.x, y -= center.y; }
	for(auto& [x, y] : to){ x -= center.x, y -= center.y; }

	i128 gx = std::__gcd(from[1].x, from[2].x);
	i128 gy = std::__gcd(from[1].y, from[2].y);
	for(auto& [x, y] : to){ if(x % gx != 0 or y % gy != 0){ 
		std::cout << "No\n";
		return; } }
	for(auto& [x, y] : from){ x /= gx, y /= gy; }
	for(auto& [x, y] : to){ x /= gx, y /= gy; }
	if(from[1].y == 0){ std::swap(from[1], from[2]); }
	//for(auto [x, y] : from){
		//std::cerr << x << " " << y << "\n";
	//}
	//for(auto [x, y] : to){
		//std::cerr << x << " " << y << "\n";
	//}

	auto [a, b] = exgcd(from[1].x, from[2].x);
	Node res0 = {from[1] * a + from[2] * b}; // x = 1
	//std::cerr << res0.x << " " << res0.y << "\n";
	assert(res0.x == 1);
	i32 weight0, weight1;
	weight0 = (1 - a * from[1].x), weight1 = (-b * from[1].x);
	Node res1 = from[1] * weight0 + from[2] * weight1; // x = 0
	//std::cerr << res1.x << " " << res1.y << "\n";
	assert(res1.x == 0);
	if(res1.y == 0){
		weight0 = (-a * from[2].x), weight1 = (1 - b * from[2].x);
		res1 = from[1] * weight0 + from[2] * weight1;
	}
	std::array<std::array<i128, 2>, 3> weight;
	for(i128 i = 0; i < 3; i++){
		weight[i].fill(0);
		i128 weight_res0 = to[i].x;
		Node rest = to[i] - res0 * weight_res0;
		if(rest.y % res1.y != 0){
			std::cout << "No\n";
			return; }
		i128 weight_res1 = rest.y / res1.y;
		//std::cerr << weight_res0 << " " << weight_res1 << "\n";
		weight[i][0] += weight_res0 * a;
		weight[i][1] += weight_res0 * b;
		weight[i][0] += weight_res1 * weight0;
		weight[i][1] += weight_res1 * weight1;
		Node res = from[1] * weight[i][0] + from[2] * weight[i][1];
		//std::cerr << weight[i][0] << " " << weight[i][1] << "!\n";
		assert(from[1] * weight[i][0] + from[2] * weight[i][1] == to[i]);
	}
	for(i128 i = 0; i < 3; i++){
		auto mod3 = [&](i128 x) -> i128 { return (x % 3 + 3) % 3; };
		if(mod3(weight[i][1] - weight[i][0]) != i){
			std::cout << "No\n";
			return; }
	}
	auto myabs = [&](i128 x) -> i128 {
		return x < 0 ? -x : x;
	};
	for(i128 t = 0; t < 2; t++){
		i128 sum = myabs(weight[1][t] - weight[0][t]) + std::abs(weight[2][t] - weight[0][t]) + std::abs(weight[2][t] - weight[1][t]);
		if(sum != 2){
			std::cout << "No\n";
			return; }
	}
	std::cout << "Yes\n";
}

signed main(){
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	
	i128 test_id = 0;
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