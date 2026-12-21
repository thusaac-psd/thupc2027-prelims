#include<bits/stdc++.h>
#define int long long
using namespace std;

int n, xa, ya, xb, yb, xc, yc, xd, yd, xe, ye, xf, yf;
int dis(int sx, int sy, int tx, int ty)
{
	return (sx - tx) * (sx - tx) + (sy - ty) * (sy - ty);
}
bool chk()
{
	bool fl = 0;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xa = xb + xc - xa;
	ya = yb + yc - ya;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xb = xa + xc - xb;
	yb = ya + yc - yb;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xc = xb + xa - xc;
	yc = yb + ya - yc;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xa = xb + xc - xa;
	ya = yb + yc - ya;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xb = xa + xc - xb;
	yb = ya + yc - yb;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xc = xb + xa - xc;
	yc = yb + ya - yc;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xa = xb + xc - xa;
	ya = yb + yc - ya;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	if(fl) return 1;
	xb = xa + xc - xb;
	yb = ya + yc - yb;
	if(dis(xa, ya, xd, yd) == dis(xb, yb, xe, ye) && dis(xa, ya, xd, yd) == dis(xc, yc, xf, yf) && (xa > xb) == (xd > xe) && (xa > xc) == (xd > xf) && (xb > xc) == (xe > xf) && (ya > yb) == (yd > ye) && (ya > yc) == (yd > yf) && (yb > yc) == (ye > yf))
	{
		if(dis(xa, ya, xb, yb) != dis(xd, yd, xe, ye)) fl = 0;
		else if(dis(xa, ya, xc, yc) != dis(xd, yd, xf, yf)) fl = 0;
		else if(dis(xb, yb, xc, yc) != dis(xe, ye, xf, yf)) fl = 0;
		else fl = 1;
	}
	return fl;
}
int gcd(int x, int y)
{
	if(!y) return x;
	return gcd(y, x % y);
}
bool chk2()
{
	int x = abs(xa - xd), y = abs(ya - yd), px = abs(xa * 2 - xb - xc), py = abs(ya * 2 - yb - yc);
	if(!px && !py) return !x && !y;
	if(!px)
	{
		if(x) return 0;
		if(y % py) return 0;
		if((y / py) & 1) return 0;
		return 1;
	}
	if(!py) 
	{
		if(y) return 0;
		if(x % px) return 0;
		if((x / px) & 1) return 0;
		return 1;
	}
	if(x % px || y % py) return 0;
	if((x / px + y / py) & 1) return 0;
	return 1;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	while(n--)
	{
		cin >> xa >> ya >> xb >> yb >> xc >> yc;
		cin >> xd >> yd >> xe >> ye >> xf >> yf;
		if(!chk())
		{
			cout << "No" << endl;
			continue;
		}
		if(!chk2())
		{
			cout << "No" << endl;
			continue;
		}
		cout << "Yes" << endl;
	}
	return 0;
}