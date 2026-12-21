#include <iostream>
using namespace std;
int n;
void solve() {
  cin>>n; n--;
  cout<<(n+1)/2<<endl;
  for(int l=1,r=(n-1)/2+1;l<=(n+1)/2;l++,r++) cout<<l<<' '<<r<<endl;
  cout.flush();
  string s; cin>>s;
  s=" "+s;
  if(n&1) {
    bool tag=true;
    for(int l=1,r=(n-1)/2+1;r<=n;l++,r++)if(s[l]=='0') {tag=false;break;}
    if(tag) return cout<<n/2+1<<endl,void();
  }
  int ans=0;
  for(int l=2,r=(n-1)/2+2;l<=(n+1)/2;l++,r++)if(s[l]=='0' and s[l-1]=='1') ans=l-1;
  for(int l=(n+1)/2-1,r=l+(n-1)/2;l>=1;l--,r--)if(s[l]=='0' and s[l+1]=='1') ans=r+1;
  cout<<(ans==0?n+1:ans)<<endl;
  cout.flush();
}
int main() {
  int t=1;
  while(t--) solve();
  return 0;
}