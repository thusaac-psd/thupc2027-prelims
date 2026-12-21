#include<bits/stdc++.h>
using namespace std;

bool b[100];

void Solve([[maybe_unused]]int testid) {
  string s, t;
  cin >> s >> t;
  fill(b, b + 100, 0);
  for(char c : s) b[c - 'a'] ^= 1;
  for(char c : t) b[c - 'a'] ^= 1;
  for(int i = 0; i < 26; ++i) {
    if(b[i]) {
      cout << "0";
      return;
    }
  }
  cout << 1;
}

int main() {
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  int T = 1;
  cin >> T;
  for(int i = 1; i <= T; Solve(i++));
  return 0;
}