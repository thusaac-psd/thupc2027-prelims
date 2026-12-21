#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::string;

constexpr int A = 26, As = A + 5;

int T;
string s;
bool fl[As];

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  for (cin >> T; T--;) {
    std::fill(fl, fl + A + 1, false);
    for (int c = 0; c < 2; ++c) {
      cin >> s;
      for (auto&& ch : s) fl[ch - 'a'] ^= 1;
    }
    bool Ans = true;
    for (int c = 0; c < A; ++c)
      if (fl[c]) {
        Ans = false;
        break;
      }
    cout.put("01"[Ans]);
  }
}