#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 505,M = 1000000007;
int T;
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> T;
	while (T--)
	{
		int x[4],y[4],u[4],v[4],d[7];
		for (int i = 1; i <= 6; i++)
			cin >> d[i],d[i] *= 2;
		x[1] = (d[1]+d[3])/2;
		x[2] = (d[3]+d[5])/2;
		x[3] = (d[1]+d[5])/2;
		y[1] = (d[2]+d[4])/2;
		y[2] = (d[4]+d[6])/2;
		y[3] = (d[2]+d[6])/2;
		for (int i = 1; i <= 6; i++)
			cin >> d[i],d[i] *= 2;
		u[1] = (d[1]+d[3])/2;
		u[2] = (d[3]+d[5])/2;
		u[3] = (d[1]+d[5])/2;
		v[1] = (d[2]+d[4])/2;
		v[2] = (d[4]+d[6])/2;
		v[3] = (d[2]+d[6])/2;
		int to1x = -(x[2]-x[1])*2,to1y = -(y[2]-y[1])*2,to2x = (x[3]-x[1])*2,to2y = (y[3]-y[1])*2;
		bool tmp = 0;
		for (int i = 1; i <= 3; i++)
		{
			int X = u[i]-x[1],Y = v[i]-y[1];
			int p = to1y*to2x-to2y*to1x;
			if ((X*to1y-Y*to1x)%p != 0 || (Y*to2x-X*to2y)%p != 0) continue;
			int a = (Y*to2x-X*to2y)/p,b = (X*to1y-Y*to1x)/p;
		//	cout << i << ' ' << a << ' ' << b << '\n';
			if (((1+a+b-1)%3+3)%3+1 != i) continue;
			if (u[i]+(x[2]-x[1]) == u[i%3+1] && v[i]+(y[2]-y[1]) == v[i%3+1] && u[i]+(x[3]-x[1]) == u[(i+1)%3+1] && v[i]+(y[3]-y[1]) == v[(i+1)%3+1] ||
				u[i]-(x[2]-x[1]) == u[(i+1)%3+1] && v[i]-(y[2]-y[1]) == v[(i+1)%3+1] && u[i]-(x[3]-x[1]) == u[i%3+1] && v[i]-(y[3]-y[1]) == v[i%3+1])
				tmp = 1;
		}
		cout << (tmp? "Yes\n": "No\n");
	}
	return 0;
}
/*
1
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