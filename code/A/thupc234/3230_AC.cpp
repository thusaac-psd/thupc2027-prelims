#include <bits/stdc++.h>

const int inf = 0x3f3f3f3f;
const int64_t INF = 0x3f3f3f3f3f3f3f3fLL;

template <typename T, typename U>
bool chmax(T &a, const U &b) {
  if (a >= b)
    return false;
  return a = b, true;
}

template <typename T, typename U>
bool chmin(T &a, const U &b) {
  if (a <= b)
    return false;
  return a = b, true;
}

std::mt19937_64 RNG(std::chrono::steady_clock::now().time_since_epoch().count());

constexpr int MOD = 1'000'000'007;

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  std::cout << std::fixed << std::setprecision(15);

  // std::cout << __cplusplus << '\n';

  int tt = 1;
  std::cin >> tt;

  while (tt--) [&]() -> void {
    std::string S, T;
    std::cin >> S >> T;

    std::array<int, 26> A {}, B {};
    for (char c: S) {
      A[int(c - 'a')]++;
    }
    for (char c: T) {
      B[int(c - 'a')]++;
    }

    for (int i = 0; i < 26; ++i) {
      int d = abs(A[i] - B[i]);
      if (d & 1) {
        std::cout << '0';
        return ;
      }
    }
    std::cout << '1';
  }() ;

  return 0;
}