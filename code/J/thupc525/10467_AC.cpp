#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;

#define ALL(x) begin(x), end(x)
#define SZ(x) (int)(x).size()

const int kN = 3e5 + 10;
int n, a[kN];

vi ops;

void Add(int x, int y, int z) {
  assert(x < y && y < z);
  a[x] ^= 1, a[y] ^= 1, a[z] ^= 1;
  ops.push_back(y);
}

void AddL(int x, int y) {
  assert(x < y);
  a[x] ^= 1, a[y] ^= 1;
  ops.push_back(x);
}

void AddR(int x, int y) {
  assert(x < y);
  a[x] ^= 1, a[y] ^= 1;
  ops.push_back(y);
}

pair<int, int> Start() {
  for (int i = 1; i <= n - 2; i++)
    if (!a[i] && !a[i + 1] && !a[i + 2]) return {i, i + 2};
  if (!a[1] && !a[2]) return {1, 2};
  if (!a[n - 1] && !a[n]) return {n - 1, n};
  for (int i = 1; i <= n - 2; i++)
    if (a[i] == a[i + 1] && a[i + 1] == a[i + 2]) {
      Add(i, i + 1, i + 2);
      return {i, i + 2};
    }
  if (a[1] == a[2]) {
    AddL(1, 2);
    return {1, 2};
  }
  if (a[n - 1] == a[n]) {
    AddR(n - 1, n);
    return {n - 1, n};
  }
  return {0, 0};
}

void Solve() {
  string s;
  cin >> n >> s;
  for (int i = 1; i <= n; i++) a[i] = s[i - 1] - '0';

  ops.clear();
  auto [l, r] = Start();
  if (!l) {
    cout << "-1\n\n";
    return;
  }

  while (l > 1 || r < n) {
    if (l > 1 && !a[l - 1]) {
      l--;
      continue;
    }
    if (r < n && !a[r + 1]) {
      r++;
      continue;
    }
    int len_l = 0;
    while (len_l < 3 && l - len_l - 1 >= 1 && a[l - len_l - 1]) len_l++;
    int len_r = 0;
    while (len_r < 3 && r + len_r + 1 <= n && a[r + len_r + 1]) len_r++;
    if (len_l == 3) {
      Add(l - 3, l - 2, l - 1);
      continue;
    }
    if (len_r == 3) {
      Add(r + 1, r + 2, r + 3);
      continue;
    }
    if (!len_l) {
      if (len_r == 1)
        AddL(r - 1, r), Add(r - 1, r, r + 1);
      else {
        if (r == 2)
          AddL(1, 2), AddL(3, 4), AddL(1, 2);
        else
          Add(1, 2, r), Add(r, r + 1, r + 2), AddL(1, 2);
      }
    } else if (!len_r) {
      if (len_l == 1)
        AddR(l, l + 1), Add(l - 1, l, l + 1);
      else {
        if (l == n - 1)
          AddR(n - 1, n), AddR(n - 3, n - 2), AddR(n - 1, n);
        else
          Add(l, n - 1, n), Add(l - 2, l - 1, l), AddR(n - 1, n);
      }
    } else if (len_l == 2) {
      Add(l, r - 1, r);
      Add(l - 2, l - 1, l);
      r -= 2;
    } else if (len_r == 2) {
      Add(l, l + 1, r);
      Add(r, r + 1, r + 2);
      l += 2;
    } else {
      if (l == 2) {
        Add(2, r - 1, r);
        AddL(1, 2);
        Add(r - 1, r, r + 1);
      } else {
        Add(l, l + 1, r);
        Add(l - 1, l, l + 1);
        r--;
      }
    }
  }

  reverse(ALL(ops));
  cout << SZ(ops) << "\n";
  for (int x : ops) cout << x << " ";
  cout << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;
  while (T--) Solve();
}