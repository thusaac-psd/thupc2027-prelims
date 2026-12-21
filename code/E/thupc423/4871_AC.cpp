#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
string a;
int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> n;
   int m = n + 1 >> 1;
   cout << m << "\n";
   for (int i = 1; i <= m; i++) cout << i << " " << i + m - 1 << "\n";
   cout << flush, cin >> a;
   int l = -1, r = -1;
   for (int i = 0; i < m; i++)
      if (a[i] == '1') {
         if (l < 0) l = i + 1;
         r = i + 1;
      }
   if (l < 0) cout << (m << 1) << endl;
   else if (l == 1) cout << r << endl;
   else cout << l + m - 1 << endl;
   return 0;
}