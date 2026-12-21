#include <bits/stdc++.h>
#define ll long long
using namespace std;
ll n;
string s;
int main(){
  cin >> n;
  ll m = (n + 1) / 2, len = n / 2;
  cout << m << endl;
  cout.flush();
  for(int i = 2; i + len - 1 <= n; i++){
    ll r = i + len - 1;
    cout << i << " " << r << endl;
    cout.flush();
  }
  cin >> s;
  for(int i = 0; i < m; i++){
    ll l = i + 2, r = l + len - 1;
    if(s[i] == '1'){
      if(s[m - 1] == '1') cout << r; 
      else cout << l;
      cout.flush();
      return 0;
    }
  }
  cout << 1;
  cout.flush();
  return 0;
}
