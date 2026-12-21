#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll kM = 255;
string s, t;
ll q, p[kM];
int main(){
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> q;
  while(q--){
    cin >> s >> t;
    for(int i = 0; i < s.size(); i++){
      p[s[i]] ^= 1;
    }
    for(int i = 0; i < t.size(); i++){
      p[t[i]] ^= 1;
    }
    ll tmp = 0;
    for(int i = 'a'; i <= 'z'; i++){
      tmp = 1;
      if(p[i]) break;
      tmp = 0;
    }
    for(int i = 'a'; i <= 'z'; i++){
      p[i] = 0;
    }
    if(tmp) cout << 0;
    else cout << 1;
  }
  return 0;
}
