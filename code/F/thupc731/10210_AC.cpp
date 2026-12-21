#include<bits/stdc++.h>

using namespace std;

int T, n, N, M, qx[200010], qy[200010], qo[200010], t;
long long a[200010], g, c[70][50];

vector<int> v[70][50];

void Add(int x, int y, int o, long long c){
  if(c <= 0) return;
  while(c--){
    if(t > n) return;
    qx[++t] = x, qy[t] = y, qo[t] = o;
  } 
}

bool Solve(){
  N = M = t = 0;
  for(int i = 1; i <= n; i++){
    a[i] /= g;
    int x = 0, y = 0;
    while(a[i] % 2 == 0) x++, a[i] /= 2;
    while(a[i] % 3 == 0) y++, a[i] /= 3;
    if(a[i] > 1) return 0;
    v[x][y].push_back(i);
    c[x][y]++;
    N = max(N, x), M = max(M, y);
  }
  for(int i = 0; i < N; i++){
    int tmp = t;
    for(int j = M; j; j--){
      if(c[i][j] < 0) Add(i, j - 1, 3, -c[i][j]), c[i][j - 1] += c[i][j] * 3, c[i][j] = 0;
      if(c[i][j] & 1) Add(i, j - 1, 3, 1), c[i][j - 1] -= 3, c[i][j]++;
    }
    if(c[i][0] < 0 || c[i][0] & 1) return 0;
    reverse(qx + tmp + 1, qx + t + 1);
    reverse(qy + tmp + 1, qy + t + 1);
    reverse(qo + tmp + 1, qo + t + 1);
    for(int j = 0; j <= M; j++) Add(i, j, 2, c[i][j] / 2), c[i + 1][j] += c[i][j] / 2, c[i][j] = 0;
  }
  for(int i = 0; i < M; i++){
    if(c[N][i] % 3 != 0) return 0;
    Add(N, i, 3, c[N][i] / 3);
    c[N][i + 1] += c[N][i] / 3;
    c[N][i] = 0;
  }
  if(c[N][M] > 1){
    int S = c[N][M];
    while(S % 2 == 0) Add(N, M, 2, S / 2), N++, S /= 2;
    while(S % 3 == 0) Add(N, M, 3, S / 3), M++, S /= 3;
    if(S > 1) return 0;
  }
  cout << "Yes\n" << t << "\n";
  for(int i = 1; i <= t; i++){
    int x = qx[i], y = qy[i], k = qo[i], mn = n + 1;
    cout << k << " ";
    for(int j = 1; j <= k; j++){
      int z = v[x][y].back();
      cout << z << " ";
      v[x][y].pop_back();
      mn = min(mn, z);
    }
    if(k == 3) v[x][y + 1].push_back(mn);
    else v[x + 1][y].push_back(mn);
    cout << "\n";
  }
  return 1;
}

int main(){
  cin >> T;
  while(T--){
    cin >> n;
    g = 0;
    memset(c, 0, sizeof(c));
    for(int i = 1; i <= n; i++){
      cin >> a[i];
      g = __gcd(a[i], g);
    }
    if(!Solve()) cout << "No\n";
    for(int i = 0; i <= N; i++){
      for(int j = 0; j <= M; j++){
        v[i][j].clear();
      }
    }
  }
  return 0;
}