#include <bits/stdc++.h>
using namespace std;

bool solve(const string& A, const string& B) {
    array<int, 256> ca{}, cb{};
    for (const char &c : A)
      ++ca[c];
    for (const char &c: B)
      ++cb[c];
    for (int i = 'a'; i <= 'z'; ++i) {
      if ((ca[i] - cb[i]) % 2)
        return false;
    }
    return true;
}

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    string A, B;
    cin >> A >> B;
    cout << (int)solve(A, B);
  }
  cout << '\n';
  return 0;
}