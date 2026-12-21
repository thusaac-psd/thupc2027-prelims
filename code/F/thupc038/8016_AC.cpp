#include <iostream>
#include <cstdio>
#include <map>
#include <vector>
#define int long long
using namespace std;

int T;
int n;
int a[200010];
map <int,int> cnt;
int Cnt[70][70],val[70][70];
int to[5][70][70];
vector <int> id;

void ini()
{
	cnt.clear();
	for (int i = 0;i <= 65;i ++)
		for (int j = 0;j <= 65;j ++)
			Cnt[i][j] = to[2][i][j] = to[3][i][j] = 0;
}

void printfa(int x,int y)
{
	for (int ij = 0;ij <= x + y;ij ++)
		for (int i = 0;i <= min(x,ij);i ++)
		{
			int j = ij - i;
			int ct = to[2][i][j],ctt = to[3][i][j];
			// printf("* %lld %lld %lld %lld\n",i,j,ct,ctt);
			for (int k = 1;k <= n;k ++)
			{
				if (a[k] != val[i][j]) continue;
				if (ct)
				{
					if (id.size())
					{
						printf("2 %lld %lld\n",id[0],k);
						ct --;
						a[id[0]] *= 2;
						a[k] = 0;
						id.clear();
					}
					else id.push_back(k);
				}
				else if (ctt)
				{
					if (id.size() == 2)
					{
						printf("3 %lld %lld %lld\n",id[0],id[1],k);
						ctt --;
						a[id[0]] *= 3;
						a[id[1]] = 0,a[k] = 0;
						id.clear();
					}
					else id.push_back(k);
				}
			}
		}
}

void solve()
{
	scanf("%lld",&n);
	int N = 0;
	for (int i = 1;i <= n;i ++)
	{
		int x;
		scanf("%lld",&x);
		a[i] = x;
		N += x;
	}
	ini();
	int x = 0,y = 0;
	int tmp = N;
	while (tmp % 2 == 0) x ++,tmp /= 2;
	while (tmp % 3 == 0) y ++,tmp /= 3;
	for (int i = 1;i <= n;i ++)
		if (a[i] % tmp != 0)
		{
			printf("No\n");
			return ;
		}
		else a[i] /= tmp,cnt[a[i]] ++;
	for (int i = 0;i <= x;i ++)
		for (int j = 0;j <= y;j ++)
		{
			val[i][j] = (j ? val[i][j - 1] * 3 : (i ? val[i - 1][j] * 2 : 1));
			Cnt[i][j] = cnt[val[i][j]];
			// printf("%lld %lld %lld %lld\n",i,j,val[i][j],Cnt[i][j]);
		}
	Cnt[x][y] --;
	for (int j = y;j >= 1;j --)
	{
		for (int i = 0;i < x;i ++)
		{
			if (Cnt[i][j] > 0)
			{
				to[2][i][j] += (Cnt[i][j] + 1) / 2;
				Cnt[i + 1][j] += (Cnt[i][j] + 1) / 2;
				if (Cnt[i][j] & 1) Cnt[i][j - 1] -= 3,to[3][i][j - 1] ++;
			}
			else
			{
				to[3][i][j - 1] += -Cnt[i][j];
				Cnt[i][j - 1] += Cnt[i][j] * 3;
			}
		}
		// for (int I = 0;I <= x;I ++)
		// 	for (int J = 0;J <= y;J ++)
		// 		printf("%lld %c",Cnt[I][J]," \n"[J == y]);
		if (Cnt[x][j] > 0)
		{
			printf("No\n");
			return ;
		}
		if (Cnt[x][j] < 0)
		{
			to[3][x][j - 1] += -Cnt[x][j];
			Cnt[x][j - 1] += Cnt[x][j] * 3;
		}
	}
	for (int i = 0;i < x;i ++)
	{
		if (Cnt[i][0] > 0 && !(Cnt[i][0] & 1))
		{
			to[2][i][0] += Cnt[i][0] / 2;
			Cnt[i + 1][0] += Cnt[i][0] / 2;
		}
		else if ((Cnt[i][0] & 1) || Cnt[i][0] < 0)
		{
			printf("No\n");
			return ;
		}
	}
	if (Cnt[x][0])
	{
		printf("No\n");
		return ;
	}
	printf("Yes\n");
	int res = 0;
	for (int i = 0;i <= x;i ++)
		for (int j = 0;j <= y;j ++)
			res += to[2][i][j] + to[3][i][j];
	printf("%lld\n",res);
	printfa(x,y);
}

signed main()
{
	scanf("%lld",&T);
	while (T --) solve();
}