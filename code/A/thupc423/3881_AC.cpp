#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int T;
string a, b, ans;
int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> T;
   while (T--) {
      cin >> a >> b;
      int x = 0, y = 0;
      for (auto c : a) x ^= 1 << c - 'a';
      for (auto c : b) y ^= 1 << c - 'a';
      ans += x == y ? '1' : '0';
   }
   cout << ans;
   return 0;
}