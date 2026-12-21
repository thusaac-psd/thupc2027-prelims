#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pli = pair<ll, int>;
const int N = 2e5 + 5;
const ll INF = 2e18;
int n, m, q;
ll c[N], v[N], t[N];
struct Node {
  ll mn;
  pli kick;
  pli wait;
  Node() : mn(INF), kick(INF + 1, 0), wait(-1, 0) {}
  Node(ll mn_, pli kick_, pli wait_) : mn(mn_), kick(kick_), wait(wait_) {}
} tr[N << 2];
Node operator+(const Node &L, const Node &R) {
  return {min(L.mn, R.mn), min(L.kick, R.kick), max(L.wait, R.wait)};
}
int typ[N], pos[N], tim[N];
int tag[N << 2];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define LS ls, l, mid
#define RS rs, mid + 1, r
#define PLR int p = 1, int l = 1, int r = m
void psu(int p) {
  tr[p] = tr[ls] + tr[rs];
}
void psdn(int p, int val) {
  tr[p].mn += val;
  tag[p] += val;
}
void psd(int p) {
  int &l = tag[p];
  if (l) psdn(ls, l), psdn(rs, l), l = 0;
}
int ord[N];
void build(PLR) {
  if (l == r) {
    tr[p].mn = v[ord[l]];
    return;
  }
  build(LS);
  build(RS);
  psu(p);
}
void upd(int x, int st, PLR) {
  if (l == r) {
    tr[p].kick = {INF + 1, 0};
    tr[p].wait = {-1, 0};
    ll tim = t[ord[l]];
    if (st == 1)
      tr[p].wait = {tim, l};
    if (st == 2)
      tr[p].kick = {tim, l};
    return;
  }
  psd(p);
  if (x <= mid) upd(x, st, LS);
  else upd(x, st, RS);
  psu(p);
}
void tadd(int x, int y, int val, PLR) {
  if (x <= l && r <= y)
    return psdn(p, val);
  psd(p);
  if (x <= mid)
    tadd(x, y, val, LS);
  if (y > mid)
    tadd(x, y, val, RS);
  psu(p);
}
void updNode(int x, int st) {
  int Add = (typ[x] == 2) - (st == 2);
  if (Add) tadd(x, m, Add);
  typ[x] = st;
  upd(x, st);
}
// op=0: 同值取前面 / op=1: 取后面
int Find(bool op, PLR) {
  if (l == r)
    return l;
  psd(p);
  if (tr[ls].mn < tr[rs].mn || (tr[ls].mn == tr[rs].mn && !op))
    return Find(op, LS);
  return Find(op, RS);
}
Node qry(int x, int y, PLR) {
  if (x <= l && r <= y)
    return tr[p];
  psd(p);
  if (y <= mid)
    return qry(x, y, LS);
  if (x > mid)
    return qry(x, y, RS);
  return qry(x, y, LS) + qry(x, y, RS);
}
/*
0: 不用
1: 候补
2: 正在使用
*/
void add(int x) {
  updNode(x, 2);
  if (tr[1].mn < 0) {
    int fst = Find(0);
    int y = qry(1, fst).kick.second;
    updNode(y, 1);
  }
}
void del(int x) {
  int pre = typ[x];
  updNode(x, 0);
  if (pre != 2) return;
  int lst = 0;
  if (tr[1].mn == 0)
    lst = Find(1);
  if (lst == m) return;
  int y = qry(lst + 1, m).wait.second;
  if (y) updNode(y, 2);
}
int now[N], id[N];
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cin >> n >> q;
  m = n + q;
  for (int i = 1; i <= m; ++i) {
    if (i > n) cin >> id[i];
    cin >> c[i] >> t[i];
    v[i] = max(n - c[i], 0LL);
    if (t[i] == -1) t[i] = INF;
  }
  iota(now + 1, now + n + 1, 1);
  iota(ord + 1, ord + m + 1, 1);
  sort(ord + 1, ord + m + 1, [&](int x, int y) {
    return v[x] < v[y];
  });
  for (int i = 1; i <= m; ++i)
    pos[ord[i]] = i;
  build();
  for (int i = 1; i <= n; ++i)
    add(pos[i]);
  ll ans = tr[1].wait.first;
  if (ans == INF) cout << -1 << '\n';
  else cout << max(0LL, ans) << '\n'; 
  for (int i = n + 1; i <= m; ++i) {
    int x = pos[now[id[i]]];
    del(x);
    now[id[i]] = i;
    add(pos[i]);
    ans = tr[1].wait.first;
    if (ans == INF) cout << -1 << '\n';
    else cout << max(0LL, ans) << '\n'; 
  }
  return 0;
}