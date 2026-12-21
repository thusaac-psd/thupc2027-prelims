#include<bits/stdc++.h>
#define int long long
using namespace std;
const int bs = 1000000000;
int t , xa , ya , xb , yb , xc , yc , ua , va , ub , vb , uc , vc;
struct p
{
	int x , y;
	inline p operator + (const p &other) const
	{
		return {x + other.x , y + other.y};
	}
	inline p operator - (const p &other) const
	{
		return {x - other.x , y - other.y};
	}
	inline p operator * (const int &other) const
	{
		return {x * other , y * other};
	}
	inline p operator / (const int &other) const
	{
		return {x / other , y / other};
	}
	inline bool operator < (const p &other) const
	{
		if(x == other.x)
		{
			return y < other.y;
		}
		return x < other.x;
	}
	inline bool operator > (const p &other) const
	{
		if(x == other.x)
		{
			return y > other.y;
		}
		return x > other.x;
	}
	inline bool operator == (const p &other) const
	{
		return (x == other.x) && (y == other.y);
	}
	inline bool operator != (const p &other) const
	{
		return (x != other.x) || (y != other.y);
	}
	inline int cross(p q)
	{
		return x * q.y - y * q.x;
	}
}a , b , c , d , e , f , l11 , l12 , l13 , l21 , l22 , l23;
signed main()
{
	ios::sync_with_stdio(0);
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> t;
	while(t--)
	{
		cin >> xa >> ya >> xb >> yb >> xc >> yc >> ua >> va >> ub >> vb >> uc >> vc;
		xa += bs;
		ya += bs;
		xb += bs;
		yb += bs;
		xc += bs;
		yc += bs;
		ua += bs;
		va += bs;
		ub += bs;
		vb += bs;
		uc += bs;
		vc += bs;
		a = {xa , ya};
		b = {xb , yb};
		c = {xc , yc};
		d = {ua , va};
		e = {ub , vb};
		f = {uc , vc};
		l11 = a - b;
		l12 = b - c;
		l13 = c - a;
		l21 = d - e;
		l22 = e - f;
		l23 = f - d;
		if(l11 > l12)
		{
			swap(l11 , l12);
		}
		if(l12 > l13)
		{
			swap(l12 , l13);
		}
		if(l11 > l12)
		{
			swap(l11 , l12);
		}
		if(l21 > l22)
		{
			swap(l21 , l22);
		}
		if(l22 > l23)
		{
			swap(l22 , l23);
		}
		if(l21 > l22)
		{
			swap(l21 , l22);
		}
		if(abs((b + c - a * 2).cross(b * 2 - c - a)) != abs((e + f - d * 2).cross(e * 2 - f - d)))
		{
			cout << "No\n";
			continue;
		}
		if((d - a).cross(b * 2 - c - a) % (b + c - a * 2).cross(b * 2 - c - a))
		{
			cout << "No\n";
			continue;
		}
		if((b + c - a * 2).cross(d - a) % (b + c - a * 2).cross(b * 2 - c - a))
		{
			cout << "No\n";
			continue;
		}
		if(l11 != l21 || l12 != l22 || l13 != l23)
		{
			cout << "No\n";
			continue;
		}
		cout << "Yes\n";
	}
	return 0; 
}