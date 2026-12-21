#include <bits/stdc++.h>
using namespace std;
constexpr int MAXN = 200005;
int n, m, N; int64_t A[MAXN], Sum; 
vector<vector<int>> Ans;
vector<int> Cnt, R, D;
auto split(int64_t v){
  int x = 0, y = 0;
  while(v % 2 == 0) v /= 2, x++;
  while(v % 3 == 0) v /= 3, y++;
  return make_tuple(x, y, v - 1);
}
int& at(int i, int j){return Cnt[i * (m + 1) + j];}
int id(int i, int j){return i * (m + 1) + j;}
vector<vector<int>> Data;
bool solve(){
  cin >> N, Sum = A[0] = 0, Ans.clear(); 
  for(int i = 1; i <= N; i++) cin >> A[i], A[0] = gcd(A[0], A[i]);
  for(int i = 1; i <= N; i++) Sum += A[i] /= A[0];
  auto [u, v, _] = split(Sum); if(_) return 0; else n = u, m = v;
  Cnt.clear(), Cnt.resize((n + 1) * (m + 1), 0), at(n, m)++;
  R.clear(), R.resize((n + 1) * (m + 1), 0);
  D.clear(), D.resize((n + 1) * (m + 1), 0);
  for(int i = 1; i <= N; i++){
    auto [x, y, __] = split(A[i]); if(__ || x > n || y > m) return 0;
    at(x, y)--;
  }
  for(int i = n; i >= 0; i--){
    for(int j = 0; j <  m; j++) if(at(i, j) < 0){
      int d = (-at(i, j) + 2) / 3; at(i, j) += d * 3, at(i, j + 1) -= d, R[id(i, j)] += d;
    } if(at(i, m) < 0) return 0;
    for(int j = 0; j <= m; j++) if(at(i, j) > 0){
      if(!i) return 0;
      int d = at(i, j); at(i, j) -= d, at(i - 1, j) += d * 2, D[id(i - 1, j)] += d;
    }
  }
  Data.clear(), Data.resize((n + 1) * (m + 1), vector<int>());
  for(int i = 1; i <= N; i++){
    auto [x, y, __] = split(A[i]); Data[id(x, y)].push_back(i);
  }
  for(int i = 0; i <= n; i++) for(int j = 0; j <= m; j++){
    sort(Data[id(i, j)].begin(), Data[id(i, j)].end());
    while(D[id(i, j)]--){
      int i2 = Data[id(i, j)].back(); Data[id(i, j)].pop_back();
      int i1 = Data[id(i, j)].back(); Data[id(i, j)].pop_back();
      Ans.emplace_back(vector<int>({i1, i2    })), Data[id(i + 1, j)].push_back(i1);
    }
    while(R[id(i, j)]--){
      int i3 = Data[id(i, j)].back(); Data[id(i, j)].pop_back();
      int i2 = Data[id(i, j)].back(); Data[id(i, j)].pop_back();
      int i1 = Data[id(i, j)].back(); Data[id(i, j)].pop_back();
      Ans.emplace_back(vector<int>({i1, i2, i3})), Data[id(i, j + 1)].push_back(i1);
    }
  }
  return 1;
}
int main(){
  cin.tie(nullptr)->sync_with_stdio(false);
  int _; for(cin >> _; _--;) if(solve()){
    cout << "Yes\n" << Ans.size() << '\n';
    for(auto &v: Ans){cout << v.size(); for(auto x: v){cout << ' ' << x;} cout << '\n';}
  } else cout << "No\n";
  return 0;
}