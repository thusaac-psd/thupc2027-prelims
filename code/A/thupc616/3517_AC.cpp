#include <iostream>
using namespace std;
int tag[26];
void solve() {
  for(int i=0;i<26;i++) tag[i]=0;
  string s,t; cin>>s>>t;
  for(int i=0;i<s.size();i++) tag[s[i]-'a']^=1;
  for(int i=0;i<t.size();i++) tag[t[i]-'a']^=1;
  for(int i=0;i<26;i++)if(tag[i]) return cout<<0,void();
  cout<<1;
}
int main() {
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  int t; cin>>t;
  while(t--) solve();
  return 0;
}