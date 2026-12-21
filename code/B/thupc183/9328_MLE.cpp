#include <bits/stdc++.h>
using namespace std;

bool st;

int n, tot;
char S[15000471];

#define ht long long
#define m1 1000000007
#define m2 1000000009

ht b1, b2, p1[16000471];//, p2[16000471];

struct Hash {
	int len;
	ht v1, v2;
	Hash() {
		len = 0;
		v1 = v2 = 0;
	}
	Hash getnext(char c) {
		Hash z;
		z.len = len + 1;
		z.v1 = (v1 * b1 + c) % m1;
		// z.v2 = (v2 * b2 + c) % m2;
		return z;
	}
	Hash getprev(char c) {
		Hash z;
		z.len = len + 1;
		z.v1 = (v1 + p1[len] * c) % m1;
		// z.v2 = (v2 + p2[len] * c) % m2;
		return z;
	}
	ht index() {
		return v1;
		// return v1 * m2 + v2;
	}
};

vector<map<ht, pair<vector<int>, vector<int>>>> M;

struct tmp{
	int cnt;
	bitset<16000471>vis;
	int head[16000471], nx[(int)3e7+500], to[(int)3e7+500], tot;
	// vector<int> G[16000471];
	void add(int x,int y){
		to[++tot]=y,nx[tot]=head[x],head[x]=tot;
	}
	void ae(int u, int v) {
		// G[u].push_back(v);
		add(u,v);
		if (vis[u]) {
			dfs(v);
		}
	}
	void dfs(int u) {
		if (vis[u]) {
			return;
		}
		vis[u] = 1;
		cnt += (u <= n);
		for(int i=head[u];i;i=nx[i])dfs(to[i]);
		// for (auto v : G[u]) {
		// 	dfs(v);
		// }
	}
	void clear() {
		vis.reset();
		memset(head,0,sizeof(head));
		tot=0;
		cnt=0;
	}
} G;

bool ed;

int main() {
	fprintf(stderr, "%lld\n", abs(&st - &ed));
	mt19937 rand(time(NULL));
	b1 = rand() % m1;
	b2 = rand() % m2;
	p1[0] = 1;
	// p2[0] = 1;
	for (int i = 1; i <= 15000000; i++) {
		p1[i] = p1[i - 1] * b1 % m1;
		// p2[i] = p2[i - 1] * b2 % m2;
	}
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%s", S);
		int m = strlen(S);
		if (M.size() <= m) {
			M.resize(m + 1);
		}
		auto pre = Hash();
		for (int j = 0; j < m; j++) {
			pre = pre.getnext(S[j]);
			M[j + 1][pre.index()].second.push_back(i);
		}
		auto suf = Hash();
		for (int j = m - 1; j >= 0; j--) {
			suf = suf.getprev(S[j]);
			M[m - j][suf.index()].first.push_back(i);
		}
	}
	int ans = 1e18;
	tot = n;
	G.vis[1] = G.cnt = 1;
	for (int i = (int)M.size() - 1; i >= 1; i--) {
		for (auto [_, p] : M[i]) {
			auto [V1, V2] = p;
			if (V1.empty() || V2.empty()) {
				continue;
			}
			// printf("%d %d %d\n", i, V1.size(), V2.size());
			int o = ++tot;
			for (auto j : V1) {
				G.ae(j, o);
			}
			for (auto j : V2) {
				G.ae(o, j);
			}
		}
		if (G.cnt == n) {
			ans = i;
			goto aaa;
		}
	}
	puts("0");
	exit(0);
	aaa:;
	tot = n;
	G.clear();
	G.vis[1] = G.cnt = 1;
	for (int i = (int)M.size() - 1; i >= 1; i--) {
		for (auto [_, p] : M[i]) {
			auto [V1, V2] = p;
			if (V1.empty() || V2.empty()) {
				continue;
			}
			int o = ++tot;
			for (auto j : V1) {
				G.ae(o, j);
			}
			for (auto j : V2) {
				G.ae(j, o);
			}
		}
		if (G.cnt == n) {
			printf("%d\n", min(ans, i));
			exit(0);
		}
	}
	puts("0");
}
