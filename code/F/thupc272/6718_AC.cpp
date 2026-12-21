// 全身全霊！MORE MORE JUMP!!
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>
#include <queue>
typedef long long ll;
using namespace std;
const int N = 200005, M = 65;
struct opr{int x, y, z;};
int t, n, h, w;ll a[N], b[M], d, s;
vector<int> ps[M][M];vector<opr> ans;
inline void mrg2(int x, int y){
	if (ps[x][y].size() < 2) exit(1);
	int p = ps[x][y].back();ps[x][y].pop_back();
	int q = ps[x][y].back();ps[x][y].pop_back();
	ans.push_back((opr){p, q, 0}), ps[x + 1][y].push_back(min(p, q));
}
inline void mrg3(int x, int y){
	if (ps[x][y].size() < 3) exit(1);
	int p = ps[x][y].back();ps[x][y].pop_back();
	int q = ps[x][y].back();ps[x][y].pop_back();
	int r = ps[x][y].back();ps[x][y].pop_back();
	ans.push_back((opr){p, q, r}), ps[x][y + 1].push_back(min({p, q, r}));
}
int main(){scanf("%d", &t);
	while (t --){scanf("%d", &n), d = s = 0, ans.clear();
		for (int i = 0;i < M;i ++)
		for (int j = 0;j < M;j ++) ps[i][j].clear();
		for (int i = 1;i <= n;i ++) scanf("%lld", &a[i]), d = __gcd(d, a[i]);
		for (int i = 1, p, q;i <= n;i ++){
			ll x = a[i] /= d;p = q = 0;
			while (x % 2 == 0) x /= 2, p ++;
			while (x % 3 == 0) x /= 3, q ++;
			if (x > 1) goto No;
			ps[p][q].push_back(i), s += a[i];
		}h = w = 0;
		while (s % 2 == 0) s /= 2, h ++;
		while (s % 3 == 0) s /= 3, w ++;
		if (s > 1) goto No;
		for (int i = 0;i < M;i ++)
		for (int j = 0;j < M;j ++)
		if ((i > h || j > w) && ps[i][j].size()) goto No;
		for (int i = 0;i <= h;i ++){int z = -1;
			for (int j = 0;j <= w;j ++) b[j] = ps[i][j].size();
			for (int j = 0;j <= w;j ++)
			if (b[j] + (i == h && j == w) & 1){
				if (z == -1) z = j;
				else {
					for (int k = z;k < j;k ++) b[k] -= 3, b[k + 1] ++;
					z = -1;
				}
			}if (z != -1) goto No;
			for (int j = w;j > 0;j --) if (b[j] < 0){
				ll z = 1 - b[j] >> 1;
				b[j] += z * 2, b[j - 1] -= z * 6;
			}if (b[0] < 0) goto No;
			for (int j = 0;j <= w;j ++)
			while (ps[i][j].size() > b[j]) mrg3(i, j);
			for (int j = 0;j <= w - (i == h);j ++)
			while (ps[i][j].size()) mrg2(i, j);
		}printf("Yes\n%d\n", ans.size());
		for (auto z : ans)
		if (!z.z) printf("2 %d %d\n", z.x, z.y);
		else printf("3 %d %d %d\n", z.x, z.y, z.z);
		continue;No:printf("No\n");
	}
}