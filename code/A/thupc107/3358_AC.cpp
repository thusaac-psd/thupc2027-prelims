#include <bits/stdc++.h>

using namespace std;

int t, cnt[26];
string a, b;

void Calc() {
  cin >> a >> b;
  for (int i = 0; i < a.size(); i++) {
    cnt[a[i] - 'a']++;
  }
  for (int i = 0; i < b.size(); i++) {
    cnt[b[i] - 'a']++;
  }
  for (int i = 0; i < 26; i++) {
    if (cnt[i] % 2) {
      cout << 0;
      return;
    }
  }
  cout << 1;
}

void Init() {
  for (int i = 0; i < 26; i++) {
    cnt[i] = 0;
  }
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  for (cin >> t; t; t--) {
    Calc();
    Init();
  }
  return 0;
}