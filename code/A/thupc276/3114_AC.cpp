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
  int T;cin>>T;for(;T--;){
    string a,b;cin>>a>>b;
    auto cnt=vnew(0,26,0ll);
    for(int i=0;i<-a;i++)cnt[a[i]-'a']^=1;
    for(int i=0;i<-b;i++)cnt[b[i]-'a']^=1;
    int ans=0;
    for(int i=0;i<26;i++)ans|=cnt[i];
    printf("%d",!ans);
  }
}
