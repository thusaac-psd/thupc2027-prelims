#include<bits/stdc++.h>
#define FOR(i, s, t) for(int i = (s); i <= (t); ++i)
#define ROF(i, s, t) for(int i = (s); i >= (t); --i)
#define IL inline
#define pb push_back
#define pii pair<int, int>
#define mkp make_pair
#define fi first
#define se second

using namespace std;

const int N = 1e6 + 5;

int T;
int cnt1[30], cnt2[30];

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> T;
  while(T--) {
    string A, B;
    cin >> A >> B;
    FOR(i, 0, A.length() - 1) cnt1[A[i] - 'a']++;
    FOR(i, 0, B.length() - 1) cnt2[B[i] - 'a']++;
    bool fl = 1;
    FOR(i, 0, 25) if(cnt1[i] % 2 != cnt2[i] % 2) fl = 0;
    if(fl) cout << 1;
    else cout<< 0;
    FOR(i, 0, 25) cnt1[i] = cnt2[i] = 0;
  }  
  cout << endl;
  return 0;
}
