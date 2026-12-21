#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;
int T,n,k,x,y,x2,y2,x3,y3,flag,tx,ty;
int x4,x5,x6,y4,y5,y6;
void dfs(int X,int Y,int X2,int Y2,int X3,int Y3,int step)
{
	if(step > 8 || tx || ty)return ;
	if(X - x == X2 - x2 && X3 - x3 == X2 - x2 && Y2 - Y == y2 - y && Y3 - Y2 == y3 - y2 && X - x < 0 && Y - y == 0)
	{
		tx = x - X,ty = y - Y;
		return ;
	}
	dfs(X,Y,X2,Y2,X + X2 - X3,Y + Y2 - Y3,step + 1);
	dfs(X,Y,X + X3 - X2,Y + Y3 - Y2,X3,Y3,step + 1);
	dfs(X2 + X3 - X,Y2 + Y3 - Y,X2,Y2,X3,Y3,step + 1);
}
void dfs3(int X,int Y,int X2,int Y2,int X3,int Y3,int step)
{
	if(step > 8 || tx || ty)return ;
	if(X - x == X2 - x2 && X3 - x3 == X2 - x2 && Y2 - Y == y2 - y && Y3 - Y2 == y3 - y2 && Y - y < 0 && X - x == 0)
	{
		tx = x - X,ty = y - Y;
		return ;
	}
	dfs3(X,Y,X2,Y2,X + X2 - X3,Y + Y2 - Y3,step + 1);
	dfs3(X,Y,X + X3 - X2,Y + Y3 - Y2,X3,Y3,step + 1);
	dfs3(X2 + X3 - X,Y2 + Y3 - Y,X2,Y2,X3,Y3,step + 1);
}
void dfs2(int X,int Y,int X2,int Y2,int X3,int Y3,int step)
{
	if(step > 8 || flag)return ;
	if(X == x && Y == y && X2 == x2 && Y2 == y2 && X3 == x3 && Y3 == y3)
	{
		flag = 1;
		return ;
	}
	dfs2(X,Y,X2,Y2,X + X2 - X3,Y + Y2 - Y3,step + 1);
	dfs2(X,Y,X + X3 - X2,Y + Y3 - Y2,X3,Y3,step + 1);
	dfs2(X2 + X3 - X,Y2 + Y3 - Y,X2,Y2,X3,Y3,step + 1);
}
void solve()
{
	cin >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
	cin >> x >> y >> x2 >> y2 >> x3 >> y3;flag = 0;
	x -= x4,y -= y4,x2 -= x4,y2 -= y4,x3 -= x4,y3 -= y4;
	x5 -= x4,y5 -= y4,x6 -= x4,y6 -= y4,x4 = y4 = 0;
	for(int i = 1;i <= 2;i ++)
	{
		tx = ty = 0;
		dfs(x,y,x2,y2,x3,y3,1);
		int ks = x / tx;
		x -= ks * tx,x2 -= ks * tx,x3 -= ks * tx,y -= ks * ty,y2 -= ks * ty,y3 -= ks * ty;
		tx = ty = 0;
		dfs3(x,y,x2,y2,x3,y3,1);
		//cout << tx << " " << ty << '\n';
		ks = y / ty;
		x -= ks * tx,x2 -= ks * tx,x3 -= ks * tx,y -= ks * ty,y2 -= ks * ty,y3 -= ks * ty;
	}
	//cout << x << " " << y << " " << x2 << " " << y2 << " " << x3 << " " << y3 << '\n';
	dfs2(x4,y4,x5,y5,x6,y6,1);
	cout << (flag ? "Yes\n" : "No\n");
}
signed main()
{
	//ios::sync_with_stdio(0);
	//cin.tie(0),cout.tie(0);
	cin >> T;// T = 1;
	while(T --)solve();
}