#include<bits/stdc++.h>
#define FOR(i, s, t) for(int i = (s); i <= (t); ++i)
#define ROF(i, s, t) for(int i = (s); i >= (t); --i)
#define IL inline
#define pb push_back
#define pii pair<int, int>
#define mkp make_pair
#define fi first
#define se second
#define int long long

using namespace std;

const int N = 5e6 + 5;

int T;
int n;
map<int, int> a, b;
set<int> S;
pii jl[N];
int tot = 0;

map<int, vector<int> > wz;

void addjl(int v, int gs, int k) {
  FOR(i, 1, k) jl[++tot] = mkp(v, gs);
  return;
}

signed main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> T;
  while(T--) {
    cin >> n;
    FOR(i, 1, n) {
      int x;
      cin >> x;
      a[x]++; 
      S.insert(x);
      wz[x].pb(i);
    }
    bool fl = 1;
    while(true) {
      int cur = *S.begin(), cnt = a[cur] + b[cur];
      if(b[cur]) {
        FOR(i, 1, b[cur]) addjl(cur / 6, 3, 2), addjl(cur / 2, 2, 1);
      }
      if(!cnt) {
        S.erase(cur);
        continue;
      }
      if(S.size() == 1 && cnt == 1) {
        break;
      }
      if(cnt == 1) {
        if(!b[cur * 2] && !b[cur * 3]) {
          fl = 0;
          break;
        }
        else if(b[cur * 2] && b[cur * 3]) {
          b[cur * 2]--, b[cur * 3]--;
          S.insert(cur * 6), b[cur * 6]++;
          addjl(cur / 3, 3, 2), addjl(cur / 2, 2, 3);
        }
        else if(b[cur * 2]) b[cur * 2]--, S.insert(cur * 3), a[cur * 3]++, addjl(cur / 3, 3, 2), addjl(cur, 3, 1);
        else b[cur * 3]--, S.insert(cur * 2), a[cur * 2] += 2, addjl(cur / 2, 2, 3), addjl(cur, 2, 2);
        S.erase(cur);
        continue;
      } 
      int c2 = 0;
      if(cnt % 2 == 1) c2 = 1;
      if(cnt - c2 * 3 >= 6) {
        b[cur * 6] += (cnt - c2 * 3) / 6;
        S.insert(cur * 6);
      }
      if(c2 && cnt % 6 == 1) {
        a[cur * 2] += 2, a[cur * 3]++;
        S.insert(cur * 2), S.insert(cur * 3);
        addjl(cur, 2, 2), addjl(cur, 3, 1);
      }
      else if(c2 && cnt % 6 == 5) {
        a[cur * 2]++, a[cur * 3]++;
        S.insert(cur * 2), S.insert(cur * 3);
        addjl(cur, 2, 1), addjl(cur, 3, 1);
      }
      else if(!c2 && cnt % 6 == 4) {
        if(b[cur * 2]) {
          b[cur * 2]--;
          S.insert(cur * 6), b[cur * 6]++;
          addjl(cur / 3, 3, 2);
        }
        else a[cur * 2] += 2, S.insert(cur * 2), addjl(cur, 2, 2);
      }
      else if(c2 && cnt % 6 == 3) {
        if(b[cur * 3]) {
          b[cur * 3]--;
          S.insert(cur * 6), b[cur * 6]++;
          addjl(cur / 2, 2, 3);
        }
        else a[cur * 3]++, S.insert(cur * 3), addjl(cur, 3, 1);
      }
      else if(!c2 && cnt % 6 == 2) {
        if(b[cur * 2] >= 2) {
          b[cur * 2] -= 2;
          S.insert(cur * 6), b[cur * 6]++;
          addjl(cur / 3, 3, 4);
        }
        else a[cur * 2]++, S.insert(cur * 2), addjl(cur, 2, 1);
      } 
      S.erase(cur);
    }
    if(fl) cout << "Yes\n";
    else cout << "No\n";
    if(fl) {
      cout << tot << endl;
      FOR(i, 1, tot) {
        int cur = jl[i].fi, gs = jl[i].se;
        int a, b, c;
        a = wz[cur].back(), wz[cur].pop_back();
        b = wz[cur].back(), wz[cur].pop_back();
        c = 1e9;
        if(gs == 3) c = wz[cur].back(), wz[cur].pop_back();
        if(a > b) swap(a, b);
        if(a > c) swap(a, c);
        if(b > c) swap(b, c);
        if(gs == 3) cout << gs << ' ' << a << ' ' << b << ' ' << c << '\n';
        else cout << gs << ' ' << a << ' ' << b << '\n';
        wz[cur * gs].push_back(a);
      }
    }
    S.clear(), a.clear(), b.clear(), wz.clear();
    tot = 0;
  }
  return 0;
}
