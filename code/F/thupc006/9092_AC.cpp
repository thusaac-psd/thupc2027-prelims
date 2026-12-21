#include <bits/stdc++.h>

#include <cassert>
using namespace std;
istream& fin = cin;
ostream& fout = cout;
using ui = unsigned int;
using uli = unsigned long long int;
using li = long long int;
auto toP(uli x) -> optional<pair<ui, ui>> {
  pair<ui, ui> res = {0, 0};
  while (x % 2 == 0)
    x /= 2, ++res.first;
  while (x % 3 == 0)
    x /= 3, ++res.second;
  if (x != 1)
    return {};
  else
    return res;
}
auto main(void) -> int {
  ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
  size_t T;
  fin >> T;
  while (T--) {
    size_t n;
    fin >> n;
    vector<uli> a(n);
    uli g = 0, s = 0;
    for (auto& i : a)
      fin >> i, g = gcd(g, i), s += i;
    for (auto& i : a)
      i /= g;
    s /= g;
    vector<pair<ui, ui>> p(n);
    pair<ui, ui> t;
    for (size_t i = 0; i < n; ++i) {
      auto x = toP(a[i]);
      if (!x.has_value())
        goto failed;
      p[i] = *x;
    }
    {
      auto x = toP(s);
      if (!x.has_value())
        goto failed;
      t = *x;
    }
    if (false) {
    failed:;
      fout << "No\n";
      continue;
    }
    array<array<li, 100>, 100> mp = {}, target = {}, history = {};
    for (auto i : p)
      ++target[i.first][i.second];
    mp[t.first][t.second] = 1;
    for (ui i = 98; i < 100; --i) {
      for (ui j = 0; j < 100; ++j) {
        assert(mp[i + 1][j] >= target[i + 1][j]);
        mp[i][j] += (mp[i + 1][j] - target[i + 1][j]) * 2;
        mp[i + 1][j] = target[i + 1][j];
      }
      for (ui j = 0; j < 99; ++j) {
        if (mp[i][j] < target[i][j]) {
          auto d = (target[i][j] - mp[i][j] + 2) / 3;
          mp[i][j] += d * 3;
          mp[i][j + 1] -= d;
          history[i][j] = d;
          assert(mp[i][j] >= target[i][j]);
        }
      }
      if (mp[i][99] != 0)
        goto failed1;
    }
    assert(mp == target);
    if (false) {
    failed1:;
      fout << "No\n";
      continue;
    }
    fout << "Yes\n";
    array<array<vector<li>, 100>, 100> nodes;
    for (size_t i = 0; i < n; ++i)
      nodes[p[i].first][p[i].second].emplace_back(i);
    vector<array<ui, 3>> out;
    for (size_t i = 0; i < 99; ++i)
      for (size_t j = 0; j < 99; ++j) {
        for (size_t k = 0; k < history[i][j]; ++k) {
          out.emplace_back();
          for (auto l = 0; l < 3; ++l) {
            assert(!nodes[i][j].empty());
            out.back()[l] = nodes[i][j].back();
            nodes[i][j].pop_back();
          }
          nodes[i][j + 1].emplace_back(
              min({out.back()[0], out.back()[1], out.back()[2]}));
        }
        if (i == t.first && j == t.second) {
          assert(nodes[i][j].size() == 1);
          break;
        }
        assert(nodes[i][j].size() % 2 == 0);
        while (!nodes[i][j].empty()) {
          out.emplace_back();
          for (auto l = 0; l < 2; ++l) {
            assert(!nodes[i][j].empty());
            out.back()[l] = nodes[i][j].back();
            nodes[i][j].pop_back();
          }
          out.back()[2] = -1u;
          nodes[i + 1][j].emplace_back(min(out.back()[0], out.back()[1]));
        }
      }
    fout << out.size() << '\n';
    for (auto [x, y, z] : out)
      if (z == -1u)
        fout << "2 " << x + 1 << ' ' << y + 1 << '\n';
      else
        fout << "3 " << x + 1 << ' ' << y + 1 << ' ' << z + 1 << '\n';
  }
  return 0;
}

