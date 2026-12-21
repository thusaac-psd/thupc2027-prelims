#include <cstdio>
#include <vector>
#include <cassert>
#include <algorithm>

using namespace std;

class tri { public: long long a; int p, q; } ts[200005];
class op { public: int a, b, c; };

vector<int> ids[65][40]; // [0, 60), [0, 38)
long long lio[65][40], nbl[65][40], aze[65][40]; // lio: 向下。nbl: 向右。aze：贷款。 / 谁把 lionblaze 砍成三块了

int main()
{
	int t;
	scanf("%d", &t);
	while(t--)
	{
		int n;
		scanf("%d", &n);
		auto wsx = [](long long x) -> tri { int p = 0, q = 0; while(x % 2 == 0) { x /= 2; p++; } while(x % 3 == 0) { x /= 3; q++; } return {x, p, q}; };
		bool fg = false;
		long long s = 0;
		for(int i=1;i<=n;i++)
		{
			long long a;
			scanf("%lld", &a);
			ts[i] = wsx(a);
			if(ts[i].a != ts[1].a) fg = true;
			s += a;
		}
		tri rs = wsx(s);
		if(fg || rs.a != ts[1].a)
		{
			printf("No\n");
			continue;
		}
		int np = rs.p, nq = rs.q;
		for(int i=0;i<=np;i++)
		{
			for(int j=0;j<=nq;j++)
			{
				ids[i][j].clear();
				lio[i][j] = nbl[i][j] = aze[i][j] = 0;
			}
		}
		vector<op> ops;
		for(int i=1;i<=n;i++)
		{
			if(ts[i].p > np || ts[i].q > nq)
			{
				fg = true;
				break;
			}
			ids[ts[i].p][ts[i].q].push_back(i);
		}
		if(fg)
		{
			printf("No\n");
			continue;
		}
		for(int p=0;p<=np;p++)
		{
			for(int q=nq;q>=0;q--)
			{
				long long rcnt = (long long)ids[p][q].size() - 3 * aze[p][q]; // 实际可使用
				if(p == np && q == nq)
				{
					if(ids[p][q].size() == 1) break;
					if(q == 0)
					{
						fg = true;
						break;
					}
					aze[p][q-1] = 1;
					continue;
				}
				if(rcnt <= 0)
				{
					nbl[p][q] = aze[p][q];
					if(rcnt == 0) continue;
					if(q == 0)
					{
						fg = true;
						break;
					}
					if(-rcnt * 3 > n)
					{
						fg = true;
						break;
					}
					aze[p][q-1] = -rcnt;
					continue;
				}
				nbl[p][q] = aze[p][q];
				lio[p][q] = (p == np && q == nq ? 0 : (rcnt + 1) / 2);
				if(lio[p][q] * 2 > rcnt)
				{
					if(q == 0)
					{
						fg = true;
						break;
					}
					aze[p][q-1] = lio[p][q] * 2 - rcnt;
				}
			}
			if(fg) break;
			for(int q=0;q<=nq;q++)
			{
				assert(p == np && q == nq && ids[p][q].size() == 1 || lio[p][q] * 2 + 3 * nbl[p][q] == ids[p][q].size());
				sort(ids[p][q].begin(), ids[p][q].end());
				while(lio[p][q]--)
				{
					ops.push_back({ids[p][q][ids[p][q].size()-2], ids[p][q].back(), -1});
					ids[p][q].pop_back();
					ids[p+1][q].push_back(ids[p][q].back());
					ids[p][q].pop_back();
				}
				while(nbl[p][q]--)
				{
					ops.push_back({ids[p][q][ids[p][q].size()-3], ids[p][q][ids[p][q].size()-2], ids[p][q].back()});
					ids[p][q].pop_back();
					ids[p][q].pop_back();
					ids[p][q+1].push_back(ids[p][q].back());
					ids[p][q].pop_back();
				}
			}
		}
		if(fg)
		{
			printf("No\n");
			continue;
		}
		printf("Yes\n%d\n", (int)ops.size());
		for(const auto &[x, y, z] : ops)
		{
			if(z == -1) printf("2 %d %d\n", x, y);
			else printf("3 %d %d %d\n", x, y, z);
		}
	}
	return 0;
} // 1-X A dance of fire and ice