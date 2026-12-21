#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define int __int128

const int INF = 1e30;
const pair<int, int> NO = {INF, INF};

struct FIN {
	template <typename T>
	FIN& operator >>(T& x) {
		x = 0; bool flg = false; char c = getchar();
		while (c < '0' || c > '9') flg |= (c == '-'), c = getchar();
		while (c >= '0' && c <= '9') x = (x << 3) + (x << 1) + c - '0', c = getchar();
		if (flg) x = -x; return *this;
	}
}fin;

struct FOUT {
	template <typename T>
	FOUT& operator <<(T x) {
		if (x < 0) x = -x, putchar('-');
		static int buf[35]; int top = 0;
		do buf[top ++ ] = x % 10, x /= 10; while (x);
		while (top) putchar(buf[ -- top] + '0');
		return *this;
	}
	FOUT& operator <<(char x) {
		putchar(x); return *this;
	}
}fout;


int u1, v1, u2, v2, u3, v3;

pair<int, int> fun(int a1, int b1, int c1, int a2, int b2, int c2) {
	if (a1 == 0 && a2 == 0) {
		assert(0);
	}
	if (a1 == 0) {
		if (c1 % b1) {
			return NO;
		}
		int y = c1 / b1;
		if ((c2 - y * b2) % a2) return NO;
		int x = (c2 - y * b2) / a2;
		return {x, y};
	}
	if (a2 == 0) {
		if (c2 % b2) {
			return NO;
		}
		int y = c2 / b2;
		if ((c1 - y * b1) % a1) return NO;
		int x = (c1 - y * b1) / a1;
		return {x, y};
	}
	
	int k = a1 * a2 / __gcd(a1, a2);
	b1 *= k/a1, c1 *= k/a1, a1 = k;
	b2 *= k/a2, c2 *= k/a2, a2 = k;
	if (b1 == b2) {
		return {INF, INF};
	}
	if ((c1 - c2) % (b1 - b2)) {
		return {INF, INF};
	}
	int y = (c1 - c2) / (b1 - b2);
	int x = c1 - b1 * y;
	if (x % a1) return {INF, INF};
	x /= a1;
	return {x, y};
}

void zhuan(int &x1, int &y1, int &x2, int &y2, int &x3, int &y3) {
	int x_ = x1, y_ = y1;
	x1 = x2, y1 = y2;
	x2 = x3, y2 = y3;
	x3 = x_, y3 = y_;
}

void zhuan2(int &x1, int &y1, int &x2, int &y2, int &x3, int &y3) {
	int x_ = x2, y_ = y2;
	x2 = x1, y2 = y1;
	x1 = x3, y1 = y3;
	x3 = x_, y3 = y_;
}

bool solve(int x1,int y1,int x2,int y2,int x3,int y3) {
	int x1_ = x1;
	int y1_ = y1;
	int x2_ = x2;
	int y2_ = y2;
	int x3_ = x3;
	int y3_ = y3;
	
	auto backup = [&]() {
		x1 = x1_;
		y1 = y1_;
		x2 = x2_;
		y2 = y2_;
		x3 = x3_;
		y3 = y3_;
	};
	
	int dx1 = x3-x1;
	int dy1 = y3-y1;
	// 平移(dx1,dy1)，编号逆时针转一下
	
	// cout << "1 : " << dx1 << ' ' << dy1 << '\n';
	
	int dx2 = x2-x1;
	int dy2 = y2-y1;
	// 平移(dx2,dy2)，编号逆时针转一下
	
	// cout << "2 : " << dx2 << ' ' << dy2 << '\n';
	
	
	auto solve = [&](int a, int b) -> bool {
		if (a != INF) {
			// 三个点都平移过去，然后，转 (a1+b1)%3 下
			int t = ((a - b) % 3 + 3) % 3;
			x1 += a * dx1 + b * dx2;
			x2 += a * dx1 + b * dx2;
			x3 += a * dx1 + b * dx2;
			y1 += a * dy1 + b * dy2;
			y2 += a * dy1 + b * dy2;
			y3 += a * dy1 + b * dy2;
			while (t -- ) zhuan(x1, y1, x2, y2, x3, y3);
			if (x1==u1&&x2==u2&&x3==u3&&
					y1==v1&&y2==v2&&y3==v3) return 1;
			backup();
		}
		return 0;
	};
	
	{
		// a1*dx1 + b1*dx2 = u1-x1
		// a1*dy1 + b1*dy2 = v1-y1
		auto [a, b] = fun(dx1, dx2, u1-x1, dy1, dy2, v1-y1);
		// cout << u1 - x1 << ' ' << v1 - y1 << ' ' <<  a << ' ' << b << '\n';
		if (solve(a, b)) return 1;
	}
	
	{
		// a1*dx1 + b1*dx2 = u1-x1
		// a1*dy1 + b1*dy2 = v1-y1
		auto [a, b] = fun(dx1, dx2, u2-x1, dy1, dy2, v2-y1);
		if (solve(a, b)) return 1;
	}
	
	{
		// a1*dx1 + b1*dx2 = u1-x1
		// a1*dy1 + b1*dy2 = v1-y1
		auto [a, b] = fun(dx1, dx2, u3-x1, dy1, dy2, v3-y1);
		if (solve(a, b)) return 1;
	}
	
	return 0;
}

bool solve() {
	int x1, y1, x2, y2, x3, y3;
	fin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	fin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	// if (x1==u1&&y1==v1&&x2==u2&&y2==v2&&x3==u3&&y3==v3) return 1;
	return solve(x1, y1, x2, y2, x3, y3) ||
				 solve(x2+x3-x1, y2+y3-y1, x2,y2,x3,y3) ||
				 solve(x1,y1, x2,y2, x1+x2-x3, y1+y2-y3) ||
				 solve(x1,y1, x1+x3-x2, y1+y3-y2, x3,y3);
}

signed main() {
	int T;
	fin >> T;
	while (T -- ) cout << (solve() ? "Yes\n" : "No\n");
	return 0;
}