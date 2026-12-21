#include <bits/stdc++.h>

using i128 = __int128;
using ll = long long;
using u64 = unsigned long long;

using namespace std;

using P = array<i128, 2>;

using Basis = array<array<i128, 2>, 2>;

istream &operator>>(istream &input, i128 &x){
    ll t;
    input >> t;
    x = t;
    return input;
}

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

i128 det(const Basis &mat) {
	return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
}

bool verify(const P &v, const Basis &A) {
	P res = app(v, adjoint(A));
	i128 d = det(A);
	return res[0] % d == 0 && res[1] % d == 0;
}

void run() {

	i128 x1, y1, x2, y2, x3, y3;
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
	
	i128 z1, w1, z2, w2, z3, w3;
	cin >> z1 >> w1 >> z2 >> w2 >> z3 >> w3;

	P q1{z1, w1};
	P q2{z2, w2};
	P q3{z3, w3};

    array<P, 3> ep = {u, v, w};
    array<P, 3> eq = {q2-q1, q3-q2, q1-q3};
    sort(ep.begin(), ep.end());
    sort(eq.begin(), eq.end());

	bool res = 
        ep == eq
	 &&	verify(q1 - p1, red)
	 && verify(q2 - p2, green)
	 && verify(q3 - p3, blue);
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