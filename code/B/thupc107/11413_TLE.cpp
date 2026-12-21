#include <bits/stdc++.h>

using namespace std;
using uLL = unsigned long long;
using Pii = pair<int, int>;

const int kMaxN = 1e6 + 5, kLen = 1.5e7 + 5;
const uLL base = 20110117;

int n, id;
uLL p[kLen];
string s[kMaxN];
char chl, chr;
vector<Pii> g[kMaxN];

namespace Sub1 {
int Val(int x, int y) {
  uLL a = 0, b = 0;
  int ans = 0;
  for (int i = 0; i < min(s[x].size(), s[y].size()); i++) {
    chl = s[x][s[x].size() - i - 1];
    chr = s[y][i];
    a += chl * p[i], b = b * base + chr;
    if (a == b) {
      ans = max(ans, i + 1);
    }
  }
  return ans;
}

void Work() {
  id = n;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      if (i != j) {
        int x = Val(i, j);
        g[i].push_back({j, x});
      }
    }
  }
}
}  // namespace Sub1

namespace Sub2 {
int ind[kMaxN + kLen], outd[kMaxN + kLen];
unordered_map<uLL, int> mp;

void Work() {
  id = n;
  for (int i = 1; i <= n; i++) {
    uLL val = 0;
    for (int j = 0; j < s[i].size(); j++) {
      val = val * base + s[i][j];
      !mp.count(val) && (mp[val] = ++id);
      ind[mp[val]]++;
      // cout << val << " ";
    }
    val = 0;
    for (int j = s[i].size() - 1; j >= 0; j--) {
      val += p[s[i].size() - 1 - j] * s[i][j];
      !mp.count(val) && (mp[val] = ++id);
      outd[mp[val]]++;
      // cout << val << " ";
    }
    // cout << "\n";
  }
  // for (int i = 1; i <= id; i++) {
  //   cout << ind[i] << " " << outd[i] << " ????\n";
  // }
  id = n;
  for (auto& i : mp) {
    if (ind[i.second] && outd[i.second]) {
      i.second = ++id;
    } else {
      i.second = 0;
    }
  }
  for (int i = 1; i <= n; i++) {
    uLL val = 0;
    for (int j = 0; j < s[i].size(); j++) {
      val = val * base + s[i][j];
      if (mp[val]) {
        g[mp[val]].push_back({i, j + 1});
      }
    }
    val = 0;
    for (int j = s[i].size() - 1; j >= 0; j--) {
      val += p[s[i].size() - 1 - j] * s[i][j];
      if (mp[val]) {
        g[i].push_back({mp[val], s[i].size() - j});
      }
    }
  }
}
}  // namespace Sub2

int dfn[kMaxN], low[kMaxN], vis[kMaxN], st[kMaxN];
int ind[kMaxN], pos[kMaxN], tot, cnt, c, mid;

void Tarjan(int u) {
  low[u] = dfn[u] = ++cnt;
  vis[st[++tot] = u] = 1;
  for (Pii i : g[u]) {
    if (i.second >= mid) {
      if (!dfn[i.first]) {
        Tarjan(i.first);
        low[u] = min(low[u], low[i.first]);
      } else if (vis[i.first]) {
        low[u] = min(low[u], dfn[i.first]);
      }
    }
  }
  if (low[u] == dfn[u]) {
    ++c;
    for (; st[tot + 1] != u; pos[st[tot]] = c, vis[st[tot--]] = 0) {
    }
  }
}

bool Check(int x) {
  mid = x;
  for (int i = 0; i <= id; i++) {
    dfn[i] = low[i] = vis[i] = st[i] = ind[i] = pos[i] = 0;
  }
  tot = cnt = c = 0;
  for (int i = 1; i <= id; i++) {
    if (!dfn[i]) {
      // cout << dfn[i] << " ???\n";
      Tarjan(i);
    }
  }
  for (int i = 1; i <= n; i++) {
    // cout << pos[i] << " ";
    if (pos[i] != pos[1]) {
      return 0;
    }
  }
  // cout << "\n";
  return 1;
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  p[0] = 1;
  for (int i = 1; i < kLen; i++) {
    p[i] = p[i - 1] * base;
  }
  cin >> n;
  // cout << n << "\n";
  for (int i = 1; i <= n; i++) {
    cin >> s[i];
  }
  if (n <= 20) {
    Sub1::Work();
  } else {
    Sub2::Work();
  }
  int l = 0, r = kLen;
  for (int mid; l < r; Check(mid) ? l = mid : r = mid - 1) {
    mid = l + r + 1 >> 1;
  }
  // for (int i = 1; i <= id; i++) {
  //   for (Pii j : g[i]) {
  //     if (j.second >= 2) {
  //       cout << i << " " << j.first << " " << j.second << "\n";
  //     }
  //   }
  // }
  // cout << Check(2) << "\n";
  cout << l;
  return 0;
}