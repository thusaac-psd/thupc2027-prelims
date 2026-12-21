#include<bits/stdc++.h>

using namespace std;

int t, f[30];
string a, b;

int main(){
  cin >> t;
  while(t--){
    cin >> a >> b;
    for(int i = 0; i < 26; i++) f[i] = 0;
    for(int i = 0; i < a.size(); i++) f[a[i] - 'a'] ^= 1;
    for(int i = 0; i < b.size(); i++) f[b[i] - 'a'] ^= 1;
    bool ans = 1;
    for(int i = 0; i < 26; i++) ans &= !f[i];
    cout << ans;
  }
  return 0;
}