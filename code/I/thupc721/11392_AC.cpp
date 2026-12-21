#include<cstdio>
#include<algorithm>
#include<cassert>
int T; 
struct Point
{
	long long x, y;
	bool operator <(const Point &other) {return x != other.x ? x < other.x : y < other.y;}
	friend Point operator +(const Point &a, const Point &b) {return Point({a.x + b.x, a.y + b.y});}
	friend Point operator -(const Point &a, const Point &b) {return Point({a.x - b.x, a.y - b.y});}
	friend bool operator !=(const Point &a, const Point &b) {return !(a == b);}
	friend bool operator ==(const Point &a, const Point &b) {return a.x == b.x && a.y == b.y;}
}p1, p2, p3, q1, q2, q3;
long long get_dist(Point p, Point q) {return (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);}
long long gcd(long long a, long long b) {return !b ? a : gcd(b, a % b);}
int main()
{
	scanf("%d", &T);
	while(T --)
	{
		scanf("%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld", &p1.x, &p1.y, &p2.x, &p2.y, &p3.x, &p3.y, &q1.x, &q1.y, &q2.x, &q2.y, &q3.x, &q3.y);
		long long x12 = p2.x - p1.x, y12 = p2.y - p1.y;
		long long x13 = p3.x - p1.x, y13 = p3.y - p1.y;
		long long x23 = p3.x - p2.x, y23 = p3.y - p2.y;
//		printf("%lld %lld %lld\n", x12, x13, x23);
//		printf("%lld %lld %lld\n", y12, y13, y23);
		bool ok = true;
		long long p, q, s1, s2, s3;
		{
			p = x13 * y12 - x12 * y13;
			q = x23 * y12 - x12 * y23;
			s1 = (q1.x - p1.x) * y12 - (q1.y - p1.y) * x12;
			s2 = (q2.x - p1.x) * y12 - (q2.y - p1.y) * x12;
			s3 = (q3.x - p1.x) * y12 - (q3.y - p1.y) * x12;
			if(p < 0) p = -p;
			if(q < 0) q = -q;
			if(s1 < 0) s1 = -s1;
			if(s2 < 0) s2 = -s2;
			if(s3 < 0) s3 = -s3;
	//		printf("%lld %lld %lld %lld %lld\n", p, q, s1, s2, s3);
	//		si mod gcd(p,q) == 0
			long long g = gcd(p, q);
	//		bool ok = true;
			if(s1 % g) ok = false;
			if(s2 % g) ok = false;
			if(s3 % g) ok = false;
		}
		{
			p = x12 * y13 - x13 * y12;
			q = x23 * y13 - x13 * y23;
			s1 = (q1.x - p1.x) * y13 - (q1.y - p1.y) * x13;
			s2 = (q2.x - p1.x) * y13 - (q2.y - p1.y) * x13;
			s3 = (q3.x - p1.x) * y13 - (q3.y - p1.y) * x13;
			if(p < 0) p = -p;
			if(q < 0) q = -q;
			if(s1 < 0) s1 = -s1;
			if(s2 < 0) s2 = -s2;
			if(s3 < 0) s3 = -s3;
	//		printf("%lld %lld %lld %lld %lld\n", p, q, s1, s2, s3);
	//		si mod gcd(p,q) == 0
			long long g = gcd(p, q);
	//		bool ok = true;
			if(s1 % g) ok = false;
			if(s2 % g) ok = false;
			if(s3 % g) ok = false;
		}
		{
			p = x12 * y23 - x23 * y12;
			q = x13 * y23 - x23 * y13;
			s1 = (q1.x - p1.x) * y23 - (q1.y - p1.y) * x23;
			s2 = (q2.x - p1.x) * y23 - (q2.y - p1.y) * x23;
			s3 = (q3.x - p1.x) * y23 - (q3.y - p1.y) * x23;
			if(p < 0) p = -p;
			if(q < 0) q = -q;
			if(s1 < 0) s1 = -s1;
			if(s2 < 0) s2 = -s2;
			if(s3 < 0) s3 = -s3;
	//		printf("%lld %lld %lld %lld %lld\n", p, q, s1, s2, s3);
	//		si mod gcd(p,q) == 0
			long long g = gcd(p, q);
	//		bool ok = true;
			if(s1 % g) ok = false;
			if(s2 % g) ok = false;
			if(s3 % g) ok = false;
		}
//		px+qy=si
		
		long long dp[5] = {get_dist(p1, p2), get_dist(p1, p3), get_dist(p2, p3)}; 
		long long dq[5] = {get_dist(q1, q2), get_dist(q1, q3), get_dist(q2, q3)};
		std::sort(dp, dp + 3);
		std::sort(dq, dq + 3);
		if(dp[0] != dq[0]) ok = false; 
		if(dp[1] != dq[1]) ok = false;
		if(dp[2] != dq[2]) ok = false; 
		if(!ok) puts("No");
		else
		{
			Point u[5] = {p1, p2, p3};
			Point v[5] = {q1, q2, q3};
			std::sort(u, u + 3);
			std::sort(v, v + 3);
			if(u[0] - u[1] != v[0] - v[1] || u[0] - u[2] != v[0] - v[2] || u[1] - u[2] != v[1] - v[2])
			{
				p1 = p2 + p3 - p1;
//				u = {p1, p2, p3};
//				v = {q1, q2, q3};
				u[0] = p1, u[1] = p2, u[2] = p3;
				v[0] = q1, v[1] = q2, v[2] = q3;
				std::sort(u, u + 3);
				std::sort(v, v + 3);
				if(u[0] - u[1] != v[0] - v[1] || u[0] - u[2] != v[0] - v[2] || u[1] - u[2] != v[1] - v[2]) ok = false;	
			}
			if(!ok) puts("No");
			else
			{
				if(!(p1 < p2)) std::swap(p1, p2), std::swap(q1, q2);
				if(!(p2 < p3)) std::swap(p2, p3), std::swap(q2, q3);
				if(!(p1 < p2)) std::swap(p1, p2), std::swap(q1, q2);
				Point tq1 = q1, tq2 = q2, tq3 = q3;
				if(!(q1 < q2)) std::swap(q1, q2);
				if(!(q2 < q3)) std::swap(q2, q3);
				if(!(q1 < q2)) std::swap(q1, q2);
				Point d1 = p2 + p3 - p1 - p1,
					  d2 = p1 + p3 - p2 - p2,
					  d3 = p1 + p2 - p3 - p3;
				long long x11 = d1.x, y11 = d1.y, x22 = d2.x, y22 = d2.y, x33 = d3.x, y33 = d3.y;
				long long P = x22 * y11 - x11 * y22;
				long long Q = x33 * y11 - x11 * y33;
				long long S1 = (q1.x - p1.x) * y11 - (q1.y - p1.y) * x11;
				long long S2 = (q2.x - p1.x) * y11 - (q2.y - p1.y) * x11;
				long long S3 = (q3.x - p1.x) * y11 - (q3.y - p1.y) * x11;
				if(P < 0) P = -P;
				if(Q < 0) Q = -Q;
				if(S1 < 0) S1 = -S1;
				if(S2 < 0) S2 = -S2;
				if(S3 < 0) S3 = -S3;
				long long id = 0, cnt = 0;
				long long G = gcd(P, Q);
				if(S1 % G == 0) id = 1, cnt ++;
				if(S2 % G == 0) id = 2, cnt ++;
				if(S3 % G == 0) id = 3, cnt ++;
				assert(cnt == 1);
				if(id == 1) p2 = q1 + p2 - p1, p3 = q1 + p3 - p1, p1 = q1;
				if(id == 2) p2 = q2 + p2 - p1, p3 = q2 + p3 - p1, p1 = q2; 
				if(id == 3) p2 = q3 + p2 - p1, p3 = q3 + p3 - p1, p1 = q3;
				if(p1 == q1)
				{
					if(q1 == tq1 && q2 == tq2 && q3 == tq3) puts("Yes");
					else puts("No");
				}
				else if(p1 == q2)
				{
					if(q1 == tq3 && q2 == tq1 && q3 == tq2) puts("Yes");
					else puts("No");
				}
				else if(p1 == q3)
				{
					if(q1 == tq2 && q2 == tq3 && q3 == tq1) puts("Yes");
					else puts("No"); 
				}
			}
		}
	}
	return 0;
}