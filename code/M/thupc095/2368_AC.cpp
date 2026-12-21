#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int> ;

const ll inf = 1e18;
template <typename T>
bool Chkmax(T &x, T y) { return (x < y) ? (x = y, 1) : 0; }
template <typename T>
bool Chkmin(T &x, T y) { return (x > y) ? (x = y, 1) : 0; }

const int mod = 998244353;
void Add(int &x, ll y) { x = (x + y) % mod; }
int Pow(int x, int y) {
  int b = x, r = 1;
  for(; y; b = (ll)b * b % mod, y /= 2) {
    if(y & 1) r = (ll)r * b % mod;
  }
  return r;
}

int main() {
//  freopen("1.in", "r", stdin);
//  freopen("1.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cout << "Mirror\n";
  return 0;
}