#include<cstdio>
#include<algorithm>
using namespace std;

struct st
{
	long long x, y;
};

bool operator==(st a, st b)
{
	return a.x == b.x && a.y == b.y;
}

st operator+(st a, st b)
{
	return {a.x + b.x, a.y + b.y};
}

st operator-(st a, st b)
{
	return {a.x - b.x, a.y - b.y};
}

st operator-(st a)
{
	return {-a.x, -a.y};
}

st operator*(st a, long long b)
{
	return {a.x * b, a.y * b};
}

int t;
st a1, a2, a3, b1, b2, b3;

int main()
{
	scanf("%d", &t);
	while(t--)
	{
		scanf("%lld%lld%lld%lld%lld%lld", &a1.x, &a1.y, &a2.x, &a2.y, &a3.x, &a3.y);
		scanf("%lld%lld%lld%lld%lld%lld", &b1.x, &b1.y, &b2.x, &b2.y, &b3.x, &b3.y);
		a2 = a2 - a1; a3 = a3 - a1;
		b2 = b2 - b1; b3 = b3 - b1;
		b1 = b1 - a1;
		st w1 = a2, w2 = a2 - a3, w3 = -a3, w4 = -a2, w5 = a3 - a2, w6 = a3;
		if(!((b2 == w1 && b3 == w2 || b2 == w3 && b3 == w2 || b2 == w3 && b3 == w4 || b2 == w5 && b3 == w4 || b2 == w5 && b3 == w6 || b2 == w1 && b3 == w6)))
		{
			printf("No\n");
			continue;
		}
		a3 = a3 + a2;
		a2 = a2 + a2 + a2;
		while(a3.x)
		{
			a2 = a2 - a3 * (a2.x / a3.x);
			swap(a2, a3);
		}
		if(b1.x % a2.x == 0 && (b1.y - __int128(b1.x / a2.x) * a2.y) % a3.y == 0) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}