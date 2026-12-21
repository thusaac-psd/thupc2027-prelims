#include <iostream>
#include <cstdio>
#include <algorithm>
#define int long long
using namespace std;

int T;
int x[5],y[5],xx[5],yy[5],ax[5],ay[5],Ax[5],Ay[5],bc[5],Bc[5];

int gcd(int a,int b) {return (b ? gcd(b,a % b) : a);}

void solve()
{
	scanf("%lld%lld%lld%lld%lld%lld",&x[1],&y[1],&x[2],&y[2],&x[3],&y[3]);
	scanf("%lld%lld%lld%lld%lld%lld",&xx[1],&yy[1],&xx[2],&yy[2],&xx[3],&yy[3]);
	for (int i = 1;i <= 3;i ++) bc[i] = (x[i % 3 + 1] - x[i]) * (x[i % 3 + 1] - x[i]) + (y[i % 3 + 1] - y[i]) * (y[i % 3 + 1] - y[i]);
	for (int i = 1;i <= 3;i ++) Bc[i] = (xx[i % 3 + 1] - xx[i]) * (xx[i % 3 + 1] - xx[i]) + (yy[i % 3 + 1] - yy[i]) * (yy[i % 3 + 1] - yy[i]);
	sort(bc + 1,bc + 4),sort(Bc + 1,Bc + 4);
	for (int i = 1;i <= 3;i ++)
		if (bc[i] != Bc[i])
		{
			printf("No\n");
			return ;
		}
	// for (int i = 1;i <= 3;i ++) x[i] = xx[i] - x[i],y[i] = yy[i] - y[i];
	for (int i = 1;i <= 3;i ++)
		Ax[i] = x[i % 3 + 1] - x[i],Ay[i] = y[i % 3 + 1] - y[i];//printf("%d :%d %d\n",i,Ax[i],Ay[i]);
	for (int i = 1;i <= 3;i ++)
		ax[i] = Ax[i % 3 + 1] - Ax[i],ay[i] = Ay[i % 3 + 1] - Ay[i];//printf("%d :%d %d\n",i,ax[i],ay[i]);
	// int xxx = gcd(gcd(ax[1],ax[2]),ax[3]),yyy = gcd(gcd(ay[1],ay[2]),ay[3]);
	for (int i = 1;i <= 3;i ++)
	{
		int X = xx[i] - x[i],Y = yy[i] - y[i];
		// printf("*%d %d\n",X,Y);
		for (int j = 1;j <= 3;j ++)
		{
			int A = ax[j] * ay[(j + 1) % 3 + 1] - ay[j] * ax[(j + 1) % 3 + 1];
			int B = ax[j % 3 + 1] * ay[(j + 1) % 3 + 1] - ay[j % 3 + 1] * ax[(j + 1) % 3 + 1];
			int G = gcd(A,B);
			// printf("******%d %d %d\n",A,B,G);
			if (!G) continue;
			if ((X * ay[(j + 1) % 3 + 1] - Y * ax[(j + 1) % 3 + 1]) % G)
			{
				printf("No\n");
				return ;
			}
		}
		// if (X % xxx || Y % yyy)
		// {
		// 	printf("No\n");
		// 	return ;
		// }
	}
	printf("Yes\n");
}

signed main()
{
	scanf("%lld",&T);
	while (T --) solve();
}