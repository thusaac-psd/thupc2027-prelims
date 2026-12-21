#include <bits/stdc++.h>
using namespace std;
struct Vec{
  int64_t x, y;
  Vec(int64_t x = 0, int64_t y = 0): x(x), y(y){}
  Vec operator + (const Vec &o){return Vec(x + o.x, y + o.y);}
  Vec operator - (const Vec &o){return Vec(x - o.x, y - o.y);}
  bool operator < (const Vec &o) const {return x < o.x || (x == o.x && y < o.y);}
  bool operator == (const Vec &o) const {return x == o.x && y == o.y;}
  __int128 operator % (const Vec &o) const {return (__int128)x * o.y - (__int128)y * o.x;}
};
Vec A[3], B[3], DA[3], DB[3];
bool check_1(){
  for(int i = 0; i < 3; i++) if(!(DA[i] == DB[i])) return 0;
  return 1;
}
bool check_2(Vec P, Vec P1, Vec P2, Vec Q){
  Q = Q - P, P1 = P1 - P, P2 = P2 - P;
  auto d = P1 % P2;
  return Q % P2 % d == 0 && P1 % Q % d == 0;
}
bool solve(){
  for(int i = 0; i < 3; i++) cin >> A[i].x >> A[i].y;
  for(int i = 0; i < 3; i++) cin >> B[i].x >> B[i].y;
  for(int i = 0; i < 3; i++) DA[i] = A[(i + 1) % 3] - A[i];
  for(int i = 0; i < 3; i++) DB[i] = B[(i + 1) % 3] - B[i];
  sort(DA, DA + 3), sort(DB, DB + 3);
  if(!check_1()){
    for(int i = 0; i < 3; i++) DB[i] = B[i] - B[(i + 1) % 3];
    sort(DB, DB + 3); if(!check_1()) return 0;
  }
  for(int i = 0; i < 3; i++){
    auto P = A[(i + 1) % 3], Q = A[(i + 2) % 3];
    if(!check_2(A[i], P + Q - A[i], Q + Q - P, B[i])) return 0;
  }
  return 1;
}
int main(){
  int _; for(cin >> _; _--;) cout << (solve()? "Yes\n": "No\n");
  return 0;
}