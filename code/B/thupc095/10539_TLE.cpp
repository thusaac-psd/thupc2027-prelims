#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int> ;

const int inf = 1e9;
template <typename T>
bool Chkmax(T &x, T y) { return (x < y) ? (x = y, 1) : 0; }
template <typename T>
bool Chkmin(T &x, T y) { return (x > y) ? (x = y, 1) : 0; }

const int mod = 998244353;
void Add(int &x, ll y) { x = (x + y) % mod; }
int Pow(int x, int y) {
  int b = x, r = 1;
  for(; y; b = (ll)b * b % mod, y /= 2) {
    if(y & 1) r = (ll)r * b % mod;
  }
  return r;
}

const int kN = 1.5e5 + 5, kL = 1.6e7 + 5, kC = kN * 4;
int n;
int p[kN];
string s[kN];

struct Trie {
  int tot, tim;
  int fa[kL];
  int dn[kL], fail[kL], dep[kL], jp[kL], dfn[kL];
  int son[kL], nbr[kL];
  char ch[kL];
  bitset<kL> ed;
  
  int To(int x, int c) {
    for(int i = son[x]; i; i = nbr[i]) {
      if(ch[i] == c) return i;
    }
    return -1;
  }
  
  int AddTo(int x, int c) {
    if(!son[x]) {
      son[x] = ++tot;
      ch[tot] = c;
      fa[tot] = x;
      return tot;
    }
    
    int p = son[x];
    for(int i = son[x]; i; i = nbr[p = i]) {
      if(ch[i] == c) return i;
    }
    nbr[p] = ++tot;
    ch[tot] = c;
    fa[tot] = x;
    return tot;
  }
  int Insert(string s) {
    int p = 0;
    for(char c : s) p = AddTo(p, c - 'a');
    ed[p] = 1;
    return p;
  }
  
  void DFS(int x) {
    dfn[x] = ++tim;
    for(int i = son[x]; i; i = nbr[i]) DFS(i);
  }
  
  void Build() {
    queue<int> q;
    for(int i = son[0]; i; i = nbr[i]) q.push(i);
    while(q.size()) {
      int x = q.front(); q.pop();
      for(int to = son[x]; to; to = nbr[to]) {
        int c = ch[to];
        for(int f = fail[x]; ; f = fail[f]) {
          int t = To(f, c);
          if(~t) {
//            cerr << "fail (" << to << ") = " << t << endl;
            fail[to] = t;
            break;
          }
          if(!f) break;
        }
        q.push(to);
      }
    }
    
    DFS(0);
    
    for(int i = tot; ~i; i--) {
      dn[i] = ((ed[i] || !son[i] || nbr[son[i]]) ? i : dn[son[i]]);
    }
    for(int i = 1; i <= tot; i++) {
      int f = fa[i];
      dep[i] = dep[f] + 1;
//      cerr << "dep (" << i << ") = " << dep[i] << endl;
      if(dep[jp[jp[f]]] + dep[f] == 2 * dep[jp[f]]) {
        jp[i] = jp[jp[f]];
      } else {
        jp[i] = f;
      }
//      cerr << i << ": fa = " << fa[i] << ", jp = " << jp[i] << endl;
    }
  }
  
  int LCA(int x, int y) {
    if(dep[x] < dep[y]) swap(x, y);
    while(dep[x] > dep[y]) {
      x = ((dep[jp[x]] >= dep[y]) ? jp[x] : fa[x]);
    }
    if(x == y) return x;
    while(x != y) {
      if(jp[x] != jp[y]) {
        x = jp[x], y = jp[y];
      } else {
        x = fa[x], y = fa[y];
      }
    }
    return x;
  }
} trie;

int cnt;
int id[kC];
vector<int> g[kC], pos[kN];

void Build(vector<int> &v) {
  sort(v.begin(), v.end(),
    [&](int x, int y) { return trie.dfn[x] < trie.dfn[y]; });
  auto nv = v;
  for(int i = 1; i < v.size(); i++) {
    nv.push_back(trie.LCA(v[i - 1], v[i]));
  }
  sort(nv.begin(), nv.end(),
    [&](int x, int y) { return trie.dfn[x] < trie.dfn[y]; });
  nv.erase(unique(nv.begin(), nv.end()), nv.end());
  v = nv;
  for(int i = 0; i < nv.size(); i++) {
    id[nv[i]] = i + n + 1;
//    cerr << "id (" << nv[i] << ") = " << id[nv[i]] << endl;
  }
  for(int i = 1; i < nv.size(); i++) {
    int x = nv[i - 1], y = nv[i];
//    cerr << "lca (" << x << ", " << y << ") = " << trie.LCA(x, y) << endl;
    g[id[trie.LCA(x, y)]].push_back(id[y]);
//    cerr << "(" << trie.LCA(x, y) << ", 1) -> (" << y << ", 1)" << endl;
  }
//  cerr << endl;
}

int tot, num, tp;
int dfn[kC], low[kC], stk[kC], bel[kC];
bitset<kC> ins, occ;
vector<int> scc[kC], dag[kC];

void Tarjan(int x) {
  dfn[x] = low[x] = ++tot;
  stk[++tp] = x;
  ins[x] = 1;
  for(int to : g[x]) {
    if(!dfn[to]) {
      Tarjan(to);
      Chkmin(low[x], low[to]);
    } else if(ins[to]) {
      Chkmin(low[x], dfn[to]);
    }
  }
  if(dfn[x] != low[x]) return ;
  for(num++; tp; ) {
    int p = stk[tp--];
    bel[p] = num;
    ins[p] = 0;
    if(p <= n) occ[num] = 1;
    scc[num].push_back(p);
    if(p == x) return ;
  }
}

bool Toposort() {
  static int in[kC];
  for(int i = 0; i <= n * 4; i++) in[i] = 0;
  priority_queue<pii> q;
  for(int i = 1; i <= num; i++) {
    for(int to : dag[i]) in[to]++;
  }
  int qwq = 0;
  for(int i = 1; i <= num; i++) {
    if(!in[i]) q.emplace(-occ[i], i), qwq += occ[i];
  }
  while(q.size()) {
    if(qwq >= 2) return 0;
    int x = q.top().second; q.pop();
    qwq -= occ[x];
    for(int to : dag[x]) {
      if(!--in[to]) {
        q.emplace(-occ[to], to), qwq += occ[to];
      }
    }
  }
  return 1;
} 

bool Check(int lim) {
//  cerr << "----- check lim = " << lim << " -----" << endl;
  tot = num = tp = 0;
  for(int i = 0; i <= n; i++) pos[i].clear();
  for(int i = 0; i <= n * 4; i++) {
    g[i].clear();
    dfn[i] = low[i] = stk[i] = ins[i] = 0;
    scc[i].clear();
    dag[i].clear();
    occ[i] = 0;
  }
  
  static bitset<kL> vis;
  vis.reset();
  
  auto Push = [&](int x, vector<int> &v) {
    if(trie.son[x] && !trie.nbr[trie.son[x]]) x = trie.dn[x];
    if(!vis[x]) {
      vis[x] = 1;
      v.push_back(x);
//      cerr << "push " << x << endl;
    }
  } ;
  
  for(int i = 1; i <= n; i++) {
    int p = ::p[i];
    for(; trie.dep[p] >= lim; p = trie.fail[p]) {
      Push(p, pos[i]);
//      cerr << p << " " << trie.fail[p] << endl;
    }
    for(int x : pos[i]) vis[x] = 0;
//    cerr << i << " pos: ";
//    for(int x : pos[i]) cerr << x << " ";
//    cerr << endl;
  }
  
  vector<int> node {0}; 
  vis[0] = 1;
  for(int i = 1; i <= n; i++) {
    for(int x : pos[i]) Push(x, node);
  }
//  cerr << "node: ";
//  for(int i : node) cerr << i << " ";
//  cerr << endl;
  Build(node);
  
  int cnt = node.size() + n;
  for(int i = 1; i <= n; i++) {
    g[id[p[i]]].push_back(i);
//    cerr << "(" << p[i] << ", 1) -> (" << i << ", 0)" << endl; 
    for(int x : pos[i]) {
      g[i].push_back(id[x]);
//      cerr << "(" << i << ", 0) -> (" << x << ", 1)" << ", id = " << id[x] << endl;
    }
  }
  
//  for(int i = 1; i <= cnt; i++) {
//    for(int to : g[i]) {
//      cerr << i << " -> " << to << endl;
//    }
//  }
  
  for(int i = 1; i <= cnt; i++) {
    if(!dfn[i]) Tarjan(i);
  }
//  cerr << "cnt = " << cnt << endl;
//  
//  for(int i = 1; i <= num; i++) {
//    cerr << "scc (" << i << "): ";
//    for(int x : scc[i]) cerr << x << " ";
//    cerr << ", occ = " << occ[i] << endl;
//  }
  
  int sum = 0;
  for(int i = 1; i <= num; i++) sum += occ[i];
  return sum == 1;
  
//  if(num == 1) return 1;
////  cerr << "num = " << num << endl;
//  for(int i = 1; i <= num; i++) {
//    for(int x : scc[i]) {
//      for(int to : g[x]) {
//        if(bel[to] == i) continue;
//        dag[i].push_back(bel[to]);
////        cerr << "dag: " << i << " -> " << bel[to] << endl;
//      }
//    }
//  }
//  if(Toposort()) return 1;
//  return 0;
}

int main() {
//  freopen("1.in", "r", stdin);
//  freopen("1.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> n;
  for(int i = 1; i <= n; i++) cin >> s[i];
  for(int i = 1; i <= n; i++) p[i] = trie.Insert(s[i]);
//  cerr << "ok, insert" << endl;
  trie.Build();
//  cerr << "ok, build" << endl;
  
  int mn = inf;
  for(int i = 1; i <= n; i++) Chkmin<int> (mn, s[i].size());
//  cout << Check(2) << endl;
  int l = 0, r = mn + 1;
  while(l + 1 < r) {
    int mid = (l + r) >> 1;
    Check(mid) ? (l = mid) : (r = mid); 
  }
  cout << l << "\n";
  return 0;
}