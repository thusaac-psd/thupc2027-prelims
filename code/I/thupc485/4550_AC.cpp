#include <bits/stdc++.h>

typedef long long int64;

struct Vector
{
	int64 x, y;
};
Vector operator+(const Vector &a, const Vector &b)
{
	return {a.x + b.x, a.y + b.y};
}
Vector operator-(const Vector &a, const Vector &b)
{
	return {a.x - b.x, a.y - b.y};
}
Vector operator*(const int64 &k, const Vector &b)
{
	return {k * b.x, k * b.y};
}
bool operator==(const Vector &a, const Vector &b)
{
	return a.x == b.x && a.y == b.y;
}
int64 det(const Vector &a, const Vector &b)
{
	return a.x * b.y - b.x * a.y;
}

std::pair<bool, Vector> solve(Vector e1, Vector e2, Vector p)
{
	int64 d = det(e1, e2);
	int64 xx = det(p, e2);
	int64 yy = det(p, e1);
	
	if (xx % d == 0 && yy % d == 0)
	{
		int64 x = xx / d;
		int64 y = -yy / d;
		assert(p == x * e1 + y * e2);
		return {true, {x, y}};
	}
	return {false, {0, 0}};
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	
	int T;
	std::cin >> T;
	while (T--)
	{
		Vector p1, p2, p3;
		Vector q1, q2, q3;
		std::cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
		std::cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
		
		p2 = p2 - p1;
		p3 = p3 - p1;
		q1 = q1 - p1;
		q2 = q2 - p1;
		q3 = q3 - p1;
		
		auto [r1, v1] = solve(p2, p3, q1);
		auto [r2, v2] = solve(p2, p3, q2);
		auto [r3, v3] = solve(p2, p3, q3);
		if (!r1 || !r2 || !r3)
		{
			printf("No\n");
			continue;
		}
		std::vector<int64> aaa{v1.x - v1.y, v2.x - v2.y, v3.x - v3.y};
		std::vector<int64> bbb{v1.x + v1.y, v2.x + v2.y, v3.x + v3.y};
		
		std::sort(aaa.begin(), aaa.end());
		std::sort(bbb.begin(), bbb.end());
		
		if (aaa[1] == aaa[0] + 1 && aaa[2] == aaa[0] + 2 && bbb[2] == bbb[0] + 1 &&
			(v1.x - v1.y) % 3 == 0 && (v2.x - v2.y + 2) % 3 == 0 && (v3.x - v3.y + 1) % 3 == 0)
		{
			printf("Yes\n");
		}
		else
		{
			printf("No\n");
		}
	}
	
	return 0;
}

// 1 2 3
// 3 1 2
// 2 3 1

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

Yes
Yes
No
Yes
No
Yes
No

*/