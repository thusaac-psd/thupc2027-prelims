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

void Add(int x, int y) {
  assert(x < y);
  a[x] ^= 1, a[y] ^= 1;
  ops.push_back(x);
}

void Clear(int l, int r, int val) {
  for (int i = l; i <= r - 2; i++)
    if (a[i] == val && a[i + 1] == val && a[i + 2] == val) Add(i, i + 1, i + 2);
}

bool Work(string s, bool rev) {
  for (int i = 1; i <= n; i++) a[i] = s[i - 1] - '0';
  ops.clear();

  Clear(1, n, 1);

  vector<pair<int, int>> segs;
  for (int i = 1; i <= n; i++) {
    if (!a[i]) continue;
    int j = i;
    while (j <= n && a[j]) j++;
    segs.push_back({i, j - 1});
    i = j;
  }
  int c = SZ(segs);

  if (a[1] != a[2]) {
    bool ok = false;
    for (int i = 0; i < c; i++) {
      if ((i == c - 1 ? n + 1 : segs[i + 1].first) - segs[i].second - 1 >= 3) {
        ok = true;
        for (int j = i; j >= 0; j--) {
          auto [l, r] = segs[j];
          Add(r + 1, r + 2, r + 3);
          Add(l, l + 1, l + 2);
        }
        break;
      }
    }
    if (!ok) return false;
  }

  Clear(1, n, 1);

  int i = 1;
  while (i <= n) {
    if (!a[i]) {
      i++;
      continue;
    }
    if (i == n || !a[i + 1]) {
      assert(i >= 3);
      Add(i - 2, i - 1);
      Add(i - 2, i - 1, i);
      continue;
    }
    if (i == 1) {
      Add(1, 2);
      continue;
    }
    if (i == 3) {
      Add(1, 2);
      Add(3, 4);
      Add(1, 2);
      continue;
    }
    if (i == 4) {
      Add(1, 2, 3);
      Add(4, 5);
      Add(1, 2, 3);
      continue;
    }
    assert(i >= 5);
    Add(i - 2, i - 1);
    Add(i - 4, i - 3);
    Add(i - 4, i - 3, i - 2);
    Add(i - 1, i, i + 1);
  }

  reverse(ALL(ops));
  cout << SZ(ops) << "\n";
  for (int x : ops) cout << (rev ? n - x + 1 : x) << " ";
  cout << "\n";
  return true;
}

void Solve() {
  string s;
  cin >> n >> s;

  for (int i = 0; i < 2; i++) {
    if (Work(s, i)) return;
    reverse(ALL(s));
  }
  cout << "-1\n\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;
  while (T--) Solve();
}