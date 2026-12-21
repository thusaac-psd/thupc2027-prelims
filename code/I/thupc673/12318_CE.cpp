#include<bits/stdc++.h>
using namespace std;
int X1,X2,Y1,Y2;
const int inf = 1e9 + 1;
pair<int,int> gt(int x,int y)
{
	int a = X1 * Y2 - X2 * Y1,b = x * Y2 - y * X2,am = X1,ac = x * Y1,acm = X1;
	if(b % a != 0) return {inf,inf};
	int A = b/a;
	if((y - A * Y1) % Y2 != 0) return {inf,inf};
	return {A,(y - A * Y1) / Y2};
}
int main()
{
	int T;
	cin >> T;
	while(T --)
	{
		int x[5],y[5],ex[5],ey[5];
		for(int i = 1;i <= 3;i ++)
		{
			cin >> x[i] >> y[i];
		}
		for(int i = 1;i <= 3;i ++)
		{
			cin >> ex[i] >> ey[i];
		}
		X1 = x[2] - x[1];
		Y1 = y[2] - y[1];
		X2 = x[3] - x[2];
		Y2 = y[3] - y[2];
		for(int i = 1;i <= 3;i ++)
		{
			pair<int,int> a = gt(x[1] - ex[i],y[1] - ey[i]),b = gt(x[2] - ex[i + 1],y[2] - ey[i + 1]),a = gt(x[3] - ex[i + 2],y[3] - ey[i + 2]);
			if(a.first != inf && b.first != inf && c.first != inf)
			{
				
			}
		}
	}
	return 0;
 } 