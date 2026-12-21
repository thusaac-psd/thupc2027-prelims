#include <bits/stdc++.h>

const int N = 1.5e5 + 5;
const int L = 1.5e7 + 5;

int n;
std::string s[N];

int l;
char S[N + L];
bool isfirst[N + L];
int firstpos[N];
int which[N + L], sufflen[N + L];
int m, p, rk[N + L << 1], oldrk[N + L], sa[N + L << 1], id[N + L], cnt[N + L];
int height[N + L << 1];
int leftbound[N + L], rightbound[N + L], to[N + L];

std::vector <int> adj[N + L];

void getSA () {
  m = 128;

  for (int i = 1; i <= l; i++) cnt[rk[i] = S[i]]++;
  for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
  for (int i = l; i >= 1; i--) sa[cnt[rk[i]]--] = i;

  for (int w = 1; ; w <<= 1, m = p) {
    int cur = 0;
    for (int i = l - w + 1; i <= l; i++) id[++cur] = i;
    for (int i = 1; i <= l; i++)
      if (sa[i] > w) id[++cur] = sa[i] - w;

    memset(cnt, 0, sizeof(cnt));
    for (int i = 1; i <= l; i++) cnt[rk[i]]++;
    for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
    for (int i = l; i >= 1; i--) sa[cnt[rk[id[i]]]--] = id[i];

    p = 0;
    memcpy(oldrk, rk, sizeof(oldrk));
    for (int i = 1; i <= l; i++) {
      if (oldrk[sa[i]] == oldrk[sa[i - 1]] &&
          oldrk[sa[i] + w] == oldrk[sa[i - 1] + w])
        rk[sa[i]] = p;
      else
        rk[sa[i]] = ++p;
    }

    if (p == l) break;
  }
  
  for (int i = 1, k = 0; i <= l; ++i) {
	 if (rk[i] == 0) continue;
 	 if (k) --k;
 	 while (S[i + k] == S[sa[rk[i] - 1] + k]) ++k;
 	 height[rk[i]] = k;
  }
}

int dfn[N + L], low[N + L], dfncnt, stk[N + L], in_stack[N + L], tp;
int scc[N + L], sc;
int sz[N + L];

void tarjan(int u) {
  low[u] = dfn[u] = ++dfncnt, stk[++tp] = u, in_stack[u] = 1;
  for (auto v : adj[u]) {
    if (!dfn[v]) {
      tarjan(v);
      low[u] = std::min(low[u], low[v]);
    } else if (in_stack[v]) {
      low[u] = std::min(low[u], dfn[v]);
    }
  }
  if (dfn[u] == low[u]) {
    ++sc;
    do {
      scc[stk[tp]] = sc;
      sz[sc]++;
      in_stack[stk[tp]] = 0;
    } while (stk[tp--] != u);
  }
}

void addE (int x, int y) {
//	std::cerr << "E " << x << " " << y << "\n";
	adj[x].push_back(y);
}

bool check (int mid) {
	for (int i = 1; i <= m; ++ i)
		adj[i].clear();
	for (int i = 1; i <= l; ++ i) {
		if (sufflen[i] >= mid && to[i])
			addE(which[i], to[i]);
	}
	for (int i = n + 1; i <= m; ++ i) {
		for (int j = leftbound[i]; j <= rightbound[i]; ++ j)
			if (isfirst[sa[j]])
				addE(i, which[sa[j]]);
	}
	dfncnt = 0;
	std::memset(dfn, 0, sizeof dfn);
	tarjan(1);
	for (int i = 2; i <= n; ++ i)
		if (scc[i - 1] != scc[i])
			return false;
	return true;
}

int main () {
	
	std::cin >> n;
	for (int i = 1; i <= n; ++ i) {
		std::cin >> s[i];
		isfirst[l + 1] = 1;
		firstpos[i] = l + 1;
		for (int j = 0; j < s[i].size(); ++ j) {
			S[++ l] = s[i][j];
			which[l] = i;
			sufflen[l] = (int)s[i].size() - j;
		}
		S[++ l] = 'z' + 1;
	}
	
	getSA();
	
//	for (int i = 1; i <= l; ++ i)
//		std::cerr << sa[i] << " \n"[i == l];
	
	m = n;
	height[0] = -1;
	for (int i = 1; i <= l; ++ i) {
		height[i] = std::min(height[i], std::min(sufflen[sa[i]], sufflen[sa[i - 1]]));		
		if (height[i] != height[i - 1]) {
			m ++ ;
			leftbound[m] = i - 1, rightbound[m] = i;
//			if (m == 11)/
//				std::cerr << sa[i] << "\n";
		} else {
			rightbound[m] = i;
		}
	}
	
	for (int i = n + 1; i <= m; ++ i) {
		int h = height[rightbound[i]];
		for (int j = leftbound[i]; j <= rightbound[i]; ++ j)
			if (sufflen[sa[j]] == h)
				to[sa[j]] = i;
	}
	
//	std::cerr << "!" << leftbound[10] << " " << rightbound[10] << "\n";
//	std::cerr << height[rightbound[10]] << "\n";
//	for (int i = 1; i <= l; ++ i)
//		std::cerr << to[i] << " \n"[i == l];
	
	int L = 0, R = 0x3f3f3f3f;
	for (int i = 1; i <= n; ++ i)
		R = std::min(R, (int)s[i].size());
	while (L < R) {
		int M = L + R + 1 >> 1;
//		std::cerr << "MID = " << M << "\n";
		if (check(M)) L = M;
		else R = M - 1;
	}
	
	std::cout << R << "\n";
	
	return 0;
}