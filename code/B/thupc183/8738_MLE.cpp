#include <bits/stdc++.h>
using namespace std;

int n, len[150471], tot;
char *S[150471], buf[16000471], *pbuf = buf;

#define ht long long
#define m1 1000000007
#define m2 1000000009

ht b1, b2, p1[16000471], p2[16000471];

struct Hash {
	int len;
	ht v1, v2;
	Hash() {
	}
	Hash(char c) {
		len = 1;
		v1 = v2 = c;
	}
	Hash getnext(char c) {
		Hash z;
		z.len = len + 1;
		z.v1 = (v1 * b1 + c) % m1;
		z.v2 = (v2 * b2 + c) % m2;
		return z;
	}
	Hash getprev(char c) {
		Hash z;
		z.len = len + 1;
		z.v1 = (v1 + p1[len] * c) % m1;
		z.v2 = (v2 + p2[len] * c) % m2;
		return z;
	}
	ht index() {
		return v1 * m2 + v2;
	}
};

Hash *pre[150471], prebuf[16000471], *ppre = prebuf, *suf[150471], sufbuf[16000471], *psuf = sufbuf;
vector<unordered_map<ht, pair<vector<int>, vector<int>>>> M;

struct {
	int cnt, vis[16000471];
	vector<int> G[16000471];
	void ae(int u, int v) {
		G[u].push_back(v);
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
		for (auto v : G[u]) {
			dfs(v);
		}
	}
} G, G2;

int main() {
	mt19937 rand(time(NULL));
	b1 = rand() % m1;
	b2 = rand() % m2;
	p1[0] = p2[0] = 1;
	for (int i = 1; i <= 15000000; i++) {
		p1[i] = p1[i - 1] * b1 % m1;
		p2[i] = p2[i - 1] * b2 % m2;
	}
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		S[i] = pbuf;
		scanf("%s", S[i]);
		len[i] = strlen(S[i]);
		pbuf += len[i] + 1;
		if (M.size() <= len[i]) {
			M.resize(len[i] + 1);
		}
		pre[i] = ppre;
		pre[i][0] = Hash(S[i][0]);
		for (int j = 1; j < len[i]; j++) {
			pre[i][j] = pre[i][j - 1].getnext(S[i][j]);
		}
		ppre += len[i] + 1;
		for (int j = 0; j < len[i]; j++) {
			M[j + 1][pre[i][j].index()].second.push_back(i);
		}
		suf[i] = psuf;
		suf[i][len[i] - 1] = Hash(S[i][len[i] - 1]);
		for (int j = len[i] - 2; j >= 0; j--) {
			suf[i][j] = suf[i][j + 1].getprev(S[i][j]);
		}
		psuf += len[i] + 1;
		for (int j = 0; j < len[i]; j++) {
			M[len[i] - j][suf[i][j].index()].first.push_back(i);
		}
	}
	tot = n;
	G.vis[1] = G.cnt = 1;
	G2.vis[1] = G2.cnt = 1;
	for (int i = (int)M.size() - 1; i >= 1; i--) {
		for (auto [_, p] : M[i]) {
			auto [V1, V2] = p;
			if (V1.empty() || V2.empty()) {
				continue;
			}
			int o = ++tot;
			for (auto j : V1) {
				G.ae(j, o);
				G2.ae(o, j);
			}
			for (auto j : V2) {
				G.ae(o, j);
				G2.ae(j, o);
			}
		}
		if (G.cnt == n && G2.cnt == n) {
			printf("%d\n", i);
			exit(0);
		}
	}
	puts("0");
}
