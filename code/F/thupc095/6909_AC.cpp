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

const int kN = 2e5 + 5, kL2 = 62, kL3 = 40;
int n;
ll pw2[kL2], pw3[kL3];
ll a[kN];
vector<int> id[kL2][kL3];

void Init() {
  pw2[0] = pw3[0] = 1;
  for(int i = 1; i < kL2; i++) {
    pw2[i] = 2 * pw2[i - 1];
  }
  for(int i = 1; i < kL3; i++) {
    pw3[i] = 3 * pw3[i - 1];
  }
}

void Solve() {
//  static int tid = 0;
//  cerr << "test " << ++tid << endl;
  cin >> n;
  for(int i = 0; i < kL2; i++) {
    for(int j = 0; j < kL3; j++) {
      id[i][j].clear();
    }
  }
  
  map <ll, vector<int>> mp;
  for(int i = 1; i <= n; i++) {
    cin >> a[i];
    ll w = a[i];
    while(!(w % 2)) w /= 2;
    while(!(w % 3)) w /= 3;
    mp[w].push_back(i);
  }
  
  if(mp.size() != 1) {
    cout << "No\n";
    return ;
  }
  
  ll tmp = mp.begin() -> first;
  ll sum = 0;
  int mx2 = 0, mx3 = 0;
  for(int i = 1; i <= n; i++) {
    ll w = a[i] / tmp;
    sum += w;
    int c2 = 0, c3 = 0;
    while(!(w % 2)) w /= 2, c2++;
    while(!(w % 3)) w /= 3, c3++;
    id[c2][c3].push_back(i);
    Chkmax(mx2, c2), Chkmax(mx3, c3);
  }
  
  int x = 0, y = 0;
  while(!(sum % 2)) sum /= 2, x++;
  while(!(sum % 3)) sum /= 3, y++;
  if((sum != 1) || (mx2 > x) || (mx3 > y)) {
    cout << "No\n";
    return ;
  }
  
  vector<vector<int>> opr;
  
  auto AddX = [&](int x, int y) {
//    cerr << "addX: " << x << " " << y << ", " << id[x][y].size() << endl;
    auto &v = id[x][y];
    assert(v.size() >= 2);
    vector<int> tmp;
    tmp.push_back(v.back()), v.pop_back();
    tmp.push_back(v.back()), v.pop_back();
    sort(tmp.begin(), tmp.end());
    opr.push_back(tmp);
    id[x + 1][y].push_back(tmp[0]);
  } ;
  
  auto AddY = [&](int x, int y) {
//    cerr << "addY: " << x << " " << y << ", " << id[x][y].size() << endl;
    auto &v = id[x][y];
    assert(v.size() >= 3);
    vector<int> tmp;
    tmp.push_back(v.back()), v.pop_back();
    tmp.push_back(v.back()), v.pop_back();
    tmp.push_back(v.back()), v.pop_back();
    sort(tmp.begin(), tmp.end());
    opr.push_back(tmp);
    id[x][y + 1].push_back(tmp[0]);
  } ;
  
  int mnx = 0, mny = 0;
  while(1) {
//    cerr << "now: mnx = " << mnx << ", mny = " << mny << endl;
    {
      bool flag = 0;
      for(int i = 0; i < kL3; i++) {
        if(id[mnx][i].size()) { flag = 1; break; }
      }
      if(!flag) { mnx++; continue; }
    }
    
    {
      bool flag = 0;
      for(int i = 0; i < kL2; i++) {
        if(id[i][mny].size()) { flag = 1; break; }
      }
      if(!flag) { mny++; continue; }
    }
    
    if((mnx == x) && (mny == y)) break;
    
    if(mny < y) {
//      cerr << "case1" << endl;
      for(int i = x; i > mnx; i--) {
        if(id[i][mny].empty()) continue;
        if(id[i][mny].size() % 3) {
//          cerr << "from (" << i << ", " << mny << ")" << endl;
          ll need = 3 - id[i][mny].size() % 3;
          for(int j = i - 1; ~j; j--) {
            need *= 2;
//            cerr << j << ": need = " << need << endl;
            if(need <= id[j][mny].size()) {
              for(; need >= 2; need -= 2) AddX(j, mny);
              for(int k = j + 1; k < i; k++) {
                while(id[k][mny].size()) AddX(k, mny);
              }
              break;
            }
            need -= id[j][mny].size();
          }
//          cerr << "ok" << endl;
        }
        if(id[i][mny].size() % 3) {
          cout << "No\n";
          return ;
        }
        while(id[i][mny].size()) AddY(i, mny);
      }
    }
    
    if(mnx < x) {
//      cerr << "case2" << endl;
      for(int i = y; i > mny; i--) {
        if(id[mnx][i].empty()) continue;
        if(id[mnx][i].size() % 2) {
          ll need = 2 - id[mnx][i].size() % 2;
          for(int j = i - 1; ~j; j--) {
            need *= 3;
            if(need <= id[mnx][j].size()) {
              for(; need >= 3; need -= 3) AddY(mnx, j);
              for(int k = j + 1; k < i; k++) {
                while(id[mnx][k].size()) AddY(mnx, k);
              }
              break;
            }
            need -= id[mnx][j].size();
          }
        }
        if(id[mnx][i].size() % 2) {
          cout << "No\n";
          return ;
        }
        while(id[mnx][i].size()) AddX(mnx, i);
      }
    }
    
    if(id[mnx][mny].size()) {
      int sz = id[mnx][mny].size();
      if((mnx < x) && !(sz % 2)) {
        for(; sz >= 2; sz -= 2) AddX(mnx, mny);
      } else if((mny < y) && !(sz % 3)) {
        for(; sz >= 3; sz -= 3) AddY(mnx, mny);
      } else{
        cout << "No\n";
        return ;
      }
    }
  }
  
//  multiset<int> st;
//  for(int i = 1; i <= n; i++) st.insert(i);
  cout << "Yes\n";
  cout << opr.size() << "\n";
  for(auto v : opr) {
//    assert(is_sorted(v.begin(), v.end()));
    cout << v.size() << " ";
    for(int i : v) cout << i << " ";
    cout << "\n";
//    
//    cerr << "now: ";
//    for(int i : st) cerr << "(" << i << ", " << a[i] << ") ";
//    cerr << endl;
//    for(int i = 1; i < v.size(); i++) st.erase(v[i]);
    
//    for(int x : v) assert(a[x] == a[v[0]]);
//    a[v[0]] *= v.size();
  }
}

int main() {
//  freopen("1.in", "r", stdin);
//  freopen("1.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  Init();
  int t;
  cin >> t;
  while(t--) Solve();
  return 0;
}