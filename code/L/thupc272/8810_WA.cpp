// 全身全霊！MORE MORE JUMP!!
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>
#include <map>
#define mod 1000000007
using namespace std;
class edge{
	public:
		edge(int x, int y, int z, int zz){v = x, w = y, c = z, nxt = zz;}
		int v, w, c, nxt;
};
class graph{
	private:
		vector<int> head;vector<edge> e;
	public:
		void init(int n){head.clear(), e.clear();for (int i = 0;i <= n;i ++) head.emplace_back(-1);}
		graph(){}graph(int n){init(n);}
		inline int addedge(int u, int v, int w = 0, int c = 0){e.emplace_back(v, w, c, head[u]), head[u] = e.size() - 1;return e.size() - 1;}
		inline int add2edge(int u, int v, int w = 0){int tmp = addedge(u, v, w);addedge(v, u, w);return tmp;}
		inline int addfedge(int u, int v, int w, int c = 0){int tmp = addedge(u, v, w, c);addedge(v, u, 0, -c);return tmp;}
		inline int& h(int u){return head[u];}
		inline edge& operator[](int i){return e[i];}
}G;
const int N = 2005;
int t, n, k, rt, a[N], de[N], sk[N], cu[N], cv[N], pw2[N], ans;
inline void add(int& x, int y){x += y;if (x >= mod) x -= mod;}
void dfs(int u, int fa){
	for (int i = G.h(u);i != -1;i = G[i].nxt){
		int v = G[i].v;if (v == fa) continue;
		de[v] = de[u] + 1, dfs(v, u);
		if (a[v] > a[rt] || a[v] == a[rt] && v > rt)
		if (a[v] - a[rt] == de[v] + k) ans ++;
	}
}
void pfs(int u, int fa){sk[de[u]] = u;
	if (de[u] >= k + k && a[u] == de[u] - k - k + a[rt]){
		cu[sk[de[u] - k]] ++;
		if (k) cv[sk[de[u] - k + 1]] ++;
	}
	for (int i = G.h(u);i != -1;i = G[i].nxt){
		int v = G[i].v;if (v == fa) continue;
		de[v] = de[u] + 1, pfs(v, u);
	}
}
void qfs(int u, int fa, int cnt = 0){
	if (de[u] > k) add(ans, pw2[cnt] * (pw2[cu[u]] - 1ll) % mod);
	for (int i = G.h(u);i != -1;i = G[i].nxt){
		int v = G[i].v;if (v == fa) continue;
		qfs(v, u, cnt + cu[u] - cv[v]);
	}
}
void star(){map<int, int> mp;
	for (int i = 1;i <= n;i ++) if (de[i] == k) mp[a[i]] ++;
	for (auto [x, y] : mp) add(ans, pw2[y] - y - 1);
	memset(cu, 0, n + 1 << 2), memset(cv, 0, n + 1 << 2);
}
int main(){scanf("%d", &t), n = N - 5, pw2[0] = 1;
	for (int i = 1;i <= n;i ++) add(pw2[i] = pw2[i - 1], pw2[i - 1]);
	while (t --){scanf("%d%d", &n, &k), G.init(n), ans = n;
		for (int i = n - 1, u, v;i --;)
		scanf("%d%d", &u, &v), G.add2edge(u, v);
		for (int i = 1;i <= n;i ++) scanf("%d", &a[i]);
		if (k > 0 || k % 2) for (rt = 1;rt <= n;rt ++) de[rt] = 0, dfs(rt, 0);
		else {k = -k / 2;for (rt = 1;rt <= n;rt ++) de[rt] = 0, pfs(rt, 0), cu[rt] = 0, qfs(rt, 0), star();}
		printf("%d\n", ans);
	}
}