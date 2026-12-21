#include <bits/stdc++.h>
using namespace std;

using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;

const int N = 3E5 + 5;

int n;
string s;

void Proc() {
  cin >> n >> s, s = ' ' + s;
  int l = 1, r;
  while (l + 2 <= n && !(s[l] == s[l + 1] && s[l] == s[l + 2])) ++l;
  if (l <= n - 2)
    r = l + 2;
  else if (s[1] == s[2])
    l = 1, r = 2;
  else if (s[n - 1] == s[n])
    l = n - 1, r = n;
  else
    return void(cout << "-1\n");

  vector<int> op;
  if (s[l] == '1') {
    if (l + 2 == r)
      op.push_back(l + 1);
    else if (l == 1)
      op.push_back(1);
    else if (l == n - 1)
      op.push_back(n);
  }

  --l, ++r;
  while (true) {
    while (l >= 1 && s[l] == '0') --l;
    while (r <= n && s[r] == '0') ++r;
    if (!l && r == n + 1) break;

    int cl = 0, cr = 0;
    for (int x = l; x >= 1 && s[x] == '1'; --x) ++cl;
    for (int x = r; x <= n && s[x] == '1'; ++x) ++cr;

    if (cl == 3) {
      op.push_back(l - 1), l -= 3;
      continue;
    }
    if (cr == 3) {
      op.push_back(r + 1), r += 3;
      continue;
    }

    if (!cl) {
      if (cr == 1) {
        op.push_back(r - 2), op.push_back(r - 1), ++r;
        continue;
      }
      if (r + 1 == n) {
        op.push_back(n), r = n + 1;
        continue;
      }
      op.push_back(r - 2), op.push_back(r - 1), ++r;
      continue;
    }

    if (!cr) {
      if (cl == 1) {
        op.push_back(l + 2), op.push_back(l + 1), --l;
        continue;
      }
      if (l - 1 == 1) {
        op.push_back(1), l = 0;
        continue;
      }
      op.push_back(l + 2), op.push_back(l + 1), --l;
      continue;
    }

    if (cl > 1) {
      op.push_back(r - 2), op.push_back(l), l -= 2;
      op.push_back(r - 1), ++r;
      continue;
    }
    if (cr > 1) {
      op.push_back(l + 2), op.push_back(r), r += 2;
      op.push_back(l + 1), --l;
      continue;
    }

    op.push_back(l + 2), op.push_back(l + 1), --l, --r, s[r] = '1';
  }

  cout << op.size() << '\n', reverse(begin(op), end(op));
  assert(op.size() <= n - 1);
  for (int x : op) cout << x << ' ', assert(1 <= x && x <= n);
  cout << '\n';

  // string t(n + 1, '0');
  // t[0] = ' ';
  // for (int x : op) {
  //   int l = x - 1, r = x + 1;
  //   while (l >= 1 && t[l] != t[x]) --l;
  //   while (r <= n && t[r] != t[x]) ++r;
  //   t[x] ^= 1;
  //   if (l >= 1) t[l] ^= 1;
  //   if (r <= n) t[r] ^= 1;
  // }
  // assert(s == t);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) Proc();

  return 0;
}