#define protected public
#include<bits/stdc++.h>
using namespace std;
#define int decltype(0ll)
auto io=cin.tie(0)->sync_with_stdio(0);
int operator-(auto&&v){return v.size();}
#define vadd(v,...) (*new((v)._M_impl._M_finish++)auto(move(__VA_ARGS__)))
#define vnew(l,...) ({vector R(__VA_ARGS__);R.reserve(l);move(R);})
#define fn(t,f,...) auto f=[&](this auto&&f,##__VA_ARGS__)->decltype(t{})
int const INF=~0ull/5;
#define ipair pair<int,int>
#define l first
#define r second

signed main(){
  int n;cin>>n;
  n--;
  int k=n+1>>1;
  printf("%lld\n",n+2>>1);
  for(int i=0;i+k<=n;i++){
    printf("%lld %lld\n",i+1,i+k);
  }
  fflush(stdout);
  string s;cin>>s;
  int cnt=0;
  for(char c:s)if(c=='1')cnt++;
  if(cnt==0)printf("%lld",n+1);
  else if(s[0]=='1')printf("%lld",cnt);
  else printf("%lld",n-cnt+1);
  fflush(stdout);
}
