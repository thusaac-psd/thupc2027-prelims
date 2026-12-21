#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 3;
const int M = 1180;
const long long INF = 1e18 + 1;
struct Node{int a,b,c,d;};
int id[63][63],Cx;
int n,x[N],y[N],cnt;
long long a[N],minn,G;
bool dp[M][N];
int box[63][63];
vector <int> vec[63][63];
inline bool chk()
{
	G = INF / minn; Cx = 0;
	long long now = 1,tmp;
	for(int i = 0; ; i++)
	{
		id[i][0] = -1;
		if(now > G) break;
		tmp = now;
		for(int j = 0; ; j++)
		{
			if(tmp > G) break;
			box[i][j] = 0; vec[i][j].clear();
			id[i][j] = ++Cx; id[i][j + 1] = -1;
			tmp *= 3;
		}
		now *= 2;
	}
	for(int i = 1; i <= n; i++) box[x[i]][y[i]]++,vec[x[i]][y[i]].push_back(i);
	vector <Node> V;
	int pos = 0;
	for(int i = 0; i <= 60; i++)
		for(int j = 0; j <= 60; j++)
		{
			if(id[i][j] == -1) break;
			if(box[i][j] % 3 == 0)
			{
				V.push_back({i,j,box[i][j] / 3,3});
				box[i][j + 1] += box[i][j] / 3;
				box[i][j] = 0;
			}
			else if(box[i][j] >= 2)
			{
				V.push_back({i,j,1,2});
				V.push_back({i,j,(box[i][j] - 2) / 3,3});
				box[i][j + 1] += (box[i][j] - 2) / 3;
				box[i + 1][j] += 1;
				box[i][j] = 0;
			}
			else if(pos) {return false;}
			else pos = 1;
		}
	printf("Yes\n");
	vector <Node> ans;
	for(auto [x,y,c,o] : V)
		if(o == 2)
		{
			while(c--)
			{
				int a = vec[x][y].back(); vec[x][y].pop_back();
				int b = vec[x][y].back(); vec[x][y].pop_back();
				ans.push_back({2,a,b,0});
				vec[x + 1][y].push_back(a);
			}
		}
		else
		{
			while(c--)
			{
				int a = vec[x][y].back(); vec[x][y].pop_back();
				int b = vec[x][y].back(); vec[x][y].pop_back();
				int c = vec[x][y].back(); vec[x][y].pop_back();
				ans.push_back({3,a,b,c});
				vec[x][y + 1].push_back(a);
			}
		}
	printf("%d\n",ans.size());
	for(auto [o,x,y,z] : ans)
		if(o == 2) printf("2 %d %d\n",x,y);
		else printf("3 %d %d %d\n",x,y,z);
    return true;
}
void solve()
{
	scanf("%d",&n); minn = INF;
	for(int i = 1; i <= n; i++) scanf("%lld",&a[i]),minn = min(minn,a[i]);
	for(int i = 1; i <= n; i++)
	{
		if(a[i] % minn){printf("No\n"); return;}
		a[i] /= minn; x[i] = y[i] = 0; 
		while(a[i] % 2 == 0) x[i]++,a[i] /= 2;
		while(a[i] % 3 == 0) y[i]++,a[i] /= 3;
		if(a[i] != 1){printf("No\n"); return;}
	} G = INF / minn; Cx = 0;
	long long now = 1,tmp;
	for(int i = 0; ; i++)
	{
		id[i][0] = -1;
		if(now > G) break;
		tmp = now;
		for(int j = 0; ; j++)
		{
			if(tmp > G) break;
			box[i][j] = 0; vec[i][j].clear();
			id[i][j] = ++Cx; id[i][j + 1] = -1;
			tmp *= 3;
		}
		now *= 2;
	}
	for(int i = 1; i <= n; i++) box[x[i]][y[i]]++,vec[x[i]][y[i]].push_back(i);
	vector <Node> V;
	int pos = 0;
	for(int i = 0; i <= 60; i++)
		for(int j = 0; j <= 60; j++)
		{
			if(id[i][j] == -1) break;
			if(box[i][j] % 2 == 0)
			{
				V.push_back({i,j,box[i][j] / 2,2});
				box[i + 1][j] += box[i][j] / 2;
				box[i][j] = 0;
			}
			else if(box[i][j] >= 3)
			{
				V.push_back({i,j,1,3});
				V.push_back({i,j,(box[i][j] - 3) / 2,2});
				box[i + 1][j] += (box[i][j] - 3) / 2;
				box[i][j + 1] += 1;
				box[i][j] = 0;
			}
			else if(pos) {if(!chk()) printf("No\n"); return;}
			else pos = 1;
		}
	printf("Yes\n");
	vector <Node> ans;
	for(auto [x,y,c,o] : V)
		if(o == 2)
		{
			while(c--)
			{
				int a = vec[x][y].back(); vec[x][y].pop_back();
				int b = vec[x][y].back(); vec[x][y].pop_back();
				ans.push_back({2,a,b,0});
				vec[x + 1][y].push_back(a);
			}
		}
		else
		{
			while(c--)
			{
				int a = vec[x][y].back(); vec[x][y].pop_back();
				int b = vec[x][y].back(); vec[x][y].pop_back();
				int c = vec[x][y].back(); vec[x][y].pop_back();
				ans.push_back({3,a,b,c});
				vec[x][y + 1].push_back(a);
			}
		}
	printf("%d\n",ans.size());
	for(auto [o,x,y,z] : ans)
		if(o == 2) printf("2 %d %d\n",x,y);
		else printf("3 %d %d %d\n",x,y,z);
}
signed main()
{
	int T; scanf("%d",&T);
	while(T--) solve();
}