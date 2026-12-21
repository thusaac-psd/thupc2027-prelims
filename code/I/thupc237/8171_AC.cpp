#include<bits/stdc++.h>
using namespace std;
#define int long long
struct code{
	int x[3], y[3], u[3], v[3];
	bool checktri(){
		int dx, dy;
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		dx = x[2] - x[0], dy = y[2] - y[0]; swap(x[0], x[1]); swap(x[1], x[2]); swap(y[0], y[1]); swap(y[1], y[2]);
		x[0] += dx; x[1] += dx; x[2] += dx; y[0] += dy; y[1] += dy; y[2] += dy;
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		dx = x[2] - x[0], dy = y[2] - y[0]; swap(x[0], x[1]); swap(x[1], x[2]); swap(y[0], y[1]); swap(y[1], y[2]);
		x[0] += dx; x[1] += dx; x[2] += dx; y[0] += dy; y[1] += dy; y[2] += dy;
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		dx = x[2] - x[0], dy = y[2] - y[0]; swap(x[0], x[1]); swap(x[1], x[2]); swap(y[0], y[1]); swap(y[1], y[2]);
		x[0] += dx; x[1] += dx; x[2] += dx; y[0] += dy; y[1] += dy; y[2] += dy;
		x[0] = x[1] + x[2] - x[0]; y[0] = y[1] + y[2] - y[0];
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		dx = x[2] - x[0], dy = y[2] - y[0]; swap(x[0], x[1]); swap(x[1], x[2]); swap(y[0], y[1]); swap(y[1], y[2]);
		x[0] += dx; x[1] += dx; x[2] += dx; y[0] += dy; y[1] += dy; y[2] += dy;
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		dx = x[2] - x[0], dy = y[2] - y[0]; swap(x[0], x[1]); swap(x[1], x[2]); swap(y[0], y[1]); swap(y[1], y[2]);
		x[0] += dx; x[1] += dx; x[2] += dx; y[0] += dy; y[1] += dy; y[2] += dy;
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		if(u[1] - x[1] == u[0] - x[0] && v[1] - y[1] == v[0] - y[0] && u[2] - x[2] == u[0] - x[0] && v[2] - y[2] == v[0] - y[0]) return 1;
		return 0;
	}
	void operator()(){
		for(int i = 0; i < 3; i++) scanf("%lld%lld", &x[i], &y[i]);
		for(int i = 0; i < 3; i++) scanf("%lld%lld", &u[i], &v[i]);
		if(!checktri()){ puts("No"); return; }
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		// a(x[1] - x[0]) + (3w + a)(x[2] - x[0]) = u[0] - x[0]
		// a(y[1] - y[0]) + (3w + a)(y[2] - y[0]) = v[0] - y[0]
		int c1 = (x[1] + x[2] - x[0] - x[0]), c2 = 3 * (x[2] - x[0]), c3 = u[0] - x[0];
		int d1 = (y[1] + y[2] - y[0] - y[0]), d2 = 3 * (y[2] - y[0]), d3 = v[0] - y[0];
		// c1 a + c2 w = c3
		// d1 a + d2 w = d3
		// printf("%lld %lld %lld\n%lld %lld %lld\n", c1, c2, c3, d1, d2, d3);
		__int128 tx1 = c2, tx2 = c3, ty1 = d2, ty2 = d3;
		tx1 *= d1; tx2 *= d1; ty1 *= c1; ty2 *= c1;
		bool flag = 1;
		if(tx1 == ty1)
			if(tx1) flag &= ((ty2 == tx2) && !(tx2 % tx1));
			else flag &= (!tx1 && !tx2);
		else flag &= (!((ty2 - tx2) % (ty1 - tx1)));
		tx1 = c1, tx2 = c3, ty1 = d1, ty2 = d3;
		tx1 *= d2; tx2 *= d2; ty1 *= c2; ty2 *= c2;
		if(tx1 == ty1)
			if(tx1) flag &= ((ty2 == tx2) && !(tx2 % tx1));
			else flag &= (!tx1 && !tx2);
		else flag &= (!((ty2 - tx2) % (ty1 - tx1)));
		puts(flag? "Yes" : "No"); 
	}
} solve;
signed main(){
	int _; scanf("%lld", &_);
	while(_--) solve();
	return 0;
}

/*

7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/