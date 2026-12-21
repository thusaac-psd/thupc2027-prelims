#include <bits/stdc++.h>
#include <cassert>

int main() {
#ifdef LOCAL
  freopen("task.in", "r", stdin);
  freopen("task.out", "w", stdout);
  freopen("task.err", "w", stderr);
#endif

  int test;
  std::cin >> test;
  while (test--) {
    int N;
    std::cin >> N;

    long long sum = 0;
    std::vector<long long> A(N);
    
    for (auto &x: A) { std::cin >> x, sum += x; }

    int H = 0, W = 0;
    for (long long i = 1; i <= sum; i *= 2, H++);
    for (long long j = 1; j <= sum; j *= 3, W++);

    std::vector<std::vector<std::vector<int>>> buc(H, 
                                std::vector<std::vector<int>>(W));

    bool ok = true;
    std::vector<std::vector<int>> ans;
    for (int i = 0; i < N; i++) {
      auto v = sum / A[i];
      int x = H - 1, y = W - 1;
      while (v % 2 == 0) { v /= 2, x--; }
      while (v % 3 == 0) { v /= 3, y--; }
      if (v > 1) {
        ok = false;
        break;
      }
      buc[x][y].emplace_back(i);
    }

    auto Merge = [&](std::vector<int> v) {
      std::sort(v.begin(), v.end()), ans.emplace_back(v);
      return v[0];
    };

    for (int x = 0; x < H - 1; x++) {
      std::vector<int> cnt(W);
      long long need = 0;
      for (int y = W - 1; ~y; y--, need *= 3) {
        cnt[y] = need;
        long long c = (int) buc[x][y].size() - need;
        need = 0;
        if (c < 0) { need -= c, c = 0; }
        if (c & 1) { need++; }
      }
      if (need) { 
        ok = false; 
        break;
      }
      for (int y = 0; y < W; y++) {
        auto &s = buc[x][y];
        while (cnt[y]) {
          assert(s.size() >= 3);
          std::vector<int> tmp(s.end() - 3, s.end());
          s.resize(s.size() - 3), cnt[y] -= 3;
          buc[x][y + 1].emplace_back(Merge(tmp));
        }
        assert(~s.size() & 1);
        for (size_t i = 0; i < s.size(); i += 2) {
          buc[x + 1][y].emplace_back(Merge({s[i], s[i + 1]}));
        }
      }
    }

    {
      int x = H - 1;
      for (int y = 0; y < W - 1; y++) {
        auto &s = buc[x][y];
        if (s.size() % 3) {
          ok = false;
          break;
        }
        while (!s.empty()) {
          assert(s.size() >= 3);
          std::vector<int> tmp(s.end() - 3, s.end());
          s.resize(s.size() - 3);
          buc[x][y + 1].emplace_back(Merge(tmp));
        }
      }
      ok &= buc[H - 1][W - 1].size() == 1;
    }

    if (ok) {
      std::cout << "Yes\n";
      std::cout << ans.size() << '\n';
      for (const auto &arr: ans) {
        std::cout << arr.size();
        for (auto x: arr) { std::cout << ' ' << x + 1; }
        std::cout << '\n';
      }
    } else {
      std::cout << "No\n";
    }
  }

  return 0;
}