#include <bits/stdc++.h>
#define int long long
#define uint unsigned int
#define pii pair <int, int>
#define pb emplace_back
#define root 1, 1, n
#define id(x) (((x) + B - 1) / B)
#define R(x) (min((x) * B, n))
#define L(x) (((x) - 1) * B + 1)
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
#define ld(x) (lower_bound(disc.begin(), disc.end(), x) - disc.begin())
using namespace std;
const int N = 1000 + 5, K = 31;
int n, mp[N][N];
void solve(){
  string A, B; cin >> A >> B;
  int na = A.size(), nb = B.size();
  if (A.size() % 2 != B.size() % 2) return cout << 0, void();
  map <char, int> mpa, mpb;
  for (auto c : A) mpa[c] ++;
  for (auto c : B) mpb[c] ++;
  int ca = 0, cb = 0, cs = 0;
  map <char, int> spe;
  for (auto [l, c] : mpa){
    if (c % 2 == 1) ca ++, spe[l] ++;
  }
  for (auto [l, c] : mpb){
    if (c % 2 == 1) cb ++, spe[l] ++;
  }
  for (auto [l, c] : spe) if (c == 2) cs ++;
  if (na - ca >= cb - cs && nb - cb >= ca - cs) cout << 1;
  else cout << 0;
}
signed main(){
  cin.tie(0)->sync_with_stdio(0);
  int _ = 1; cin >> _;
  while (_ --) solve();
  cout << endl;
	return 0;
}