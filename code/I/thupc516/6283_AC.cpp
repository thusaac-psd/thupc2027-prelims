#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using i64 = __int128_t;
using u64 = unsigned long long;

using std::cin;
using std::cout;

using std::array;
using std::pair;
using std::string;
using std::tuple;
using std::vector;

using std::endl;
using std::max;
using std::min;
using std::sort;

using P = array<i64, 2>;

using Basis = array<array<i64, 2>, 2>;

P operator-(const P &u, const P &v) {
	return P {
		u[0] - v[0],
		u[1] - v[1]
	};
}

P app(const P &v, const Basis &A) {
	return P {
		v[0] * A[0][0] + v[1] * A[1][0],
		v[0] * A[0][1] + v[1] * A[1][1]
	};
}

Basis adjoint(const Basis &mat) {
	return Basis {
		mat[1][1], -mat[0][1],
		-mat[1][0], mat[0][0]
	};
}

i64 det(const Basis &mat) {
	return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
}

bool verify(const P &v, const Basis &A) {
	P res = app(v, adjoint(A));
	i64 d = det(A);
	return res[0] % d == 0 && res[1] % d == 0;
}

i64 distsq(const P &v) {
	return v[0] * v[0] + v[1] * v[1];
}

void run() {

	long long x1, y1, x2, y2, x3, y3;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

	P p1{x1, y1};
	P p2{x2, y2};
	P p3{x3, y3};

	P u{x2 - x1, y2 - y1};
	P v{x3 - x2, y3 - y2};
	P w{x1 - x3, y1 - y3};

	Basis red  {u - w, u - v};
	Basis green{v - u, v - w};
	Basis blue {w - v, w - u};
	
	long long z1, w1, z2, w2, z3, w3;
	cin >> z1 >> w1 >> z2 >> w2 >> z3 >> w3;

	P q1{z1, w1};
	P q2{z2, w2};
	P q3{z3, w3};

	// __int128_t dist_list1[3] = {distsq(u), distsq(v), distsq(w)};
	// __int128_t dist_list2[3] = {distsq(q2 - q1), distsq(q3 - q2), distsq(q1 - q3)};
	// sort(dist_list1, dist_list1 + 3);
	// sort(dist_list1, dist_list1 + 3);
	array<P, 3> list1 = {u, v, w};
	array<P, 3> list2 = {q2 - q1, q3 - q2, q1 - q3};
	sort(list1.begin(), list1.end());
	sort(list2.begin(), list2.end());
	bool res =
		verify(q1 - p1, red)
	 && verify(q2 - p2, green)
	 && verify(q3 - p3, blue)
	 && list1 == list2;
	//  && std::equal(list1.begin(), list1.end(), list2.begin());
	//  && distsq(u) == distsq(q2 - q1)
	//  && distsq(v) == distsq(q3 - q2)
	//  && distsq(w) == distsq(q1 - q3);
	cout << (res ? "Yes\n" : "No\n");
}

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	u64 T;
	cin >> T;
	while(T--)
		run();
	return 0;
}