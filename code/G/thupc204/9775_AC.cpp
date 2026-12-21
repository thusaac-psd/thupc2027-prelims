#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int P = 998244353;
const int N = 2e6+5;
template<typename T>inline void read(T &a)
{
	a = 0;
	int f = 1;
	char c = getchar();
	while(!isdigit(c))
	{
		if(c == '-')	f = -1;
		c = getchar();
	}
	while(isdigit(c))
		a = a * 10 + c - 48,c = getchar();
	a *= f;
}

template<typename T,typename ...L> inline void read(T &a,L &...l)
{
	read(a),read(l...);
}

int n, m;

int fa[N], vis[N], tag[N];

struct Edge {
	int x, y, z;
}arr[N], brr[N];

typedef pair<int, int> pii;


int find(int x) {
	return fa[x] == x ? x : fa[x] = find(fa[x]);
}
vector<pii> vc[N];

void DFS(int u) {
	vis[u] = 1;
	for(auto it:vc[u]) {
		tag[it.second] ++;
		if(!vis[it.first]) DFS(it.first);
	}
}

int main() {
	read(n, m);
	for(int i = 1; i <= m; i++) {
		read(arr[i].x, arr[i].y, arr[i].z);
		vc[arr[i].x].emplace_back(make_pair(arr[i].y, i));
	}
	int S, L;
	read(S, L);
	while(L--) {
		int q;
		read(q);
		arr[++m] = (Edge){q, n + 1, 0x3f3f3f3f};
		vc[q].emplace_back(n + 1, m);
	}
	n++;
	DFS(S);
	for(int i = 1; i <= n; i++) vc[i].clear(), vis[i] = 0;
	for(int i = 1; i <= m; i++) {
		vc[arr[i].y].emplace_back(arr[i].x, i);
	}
	DFS(n);
	int ed = 0;
	for(int i = 1; i <= m; i++) {
		if(tag[i] == 2) {
			// cerr<<i<<"??\n";
			brr[++ed] = arr[i];
		}
	}
	ll sum = 0;
	for(int i = 1; i <= ed; i++) {
		sum += brr[i].z;
	}
	sort(brr + 1, brr + ed + 1, [&](Edge x, Edge y) {
		return x.z > y.z;
	});
	for(int i = 1; i <= n; i++) fa[i] = i;
	for(int i = 1; i <= ed; i++) {
		int x = find(brr[i].x), y = find(brr[i].y);
		if(x == y) continue;
		sum -= brr[i].z;
		fa[x] = y;
	}
	printf("%lld\n", sum);
}

/*
	start coding at:
	finish debugging at:
	stubid mistakes:
*/

/*
  吾日三省吾身：
  你排序了吗？
  你取模了吗？
  你用%lld输出long long 了吗？
  1LL<<x写对了吗？
  判断=0用了abs()吗？
  算组合数判了a<b吗？
  线段树build()了吗？
  .size()加了(signed)吗？
  树链剖分的DFS序是在第二次更新的吗？
  修改在询问前面吗？
  线段树合并到叶子结点return了吗？
  __builtin_ctz后面需要加ll吗？
  可撤销并查集真的要路径压缩吗？
*/
