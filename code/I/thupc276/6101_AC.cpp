#define protected public
#include<bits/stdc++.h>
using namespace std;
#define int decltype(0ll)
auto io=cin.tie(0)->sync_with_stdio(0);
int operator-(auto&&v){return v.size();}
#define vadd(v,...) (*new((v)._M_impl._M_finish++)auto(move(__VA_ARGS__)))
#define vnew(l,...) ({vector R(__VA_ARGS__);R.reserve(l);move(R);})
#define fn(t,f,...) auto f=[&](__VA_ARGS__)->decltype(t{})
int const INF=~0ull/5;
using ipair=pair<int,int>;
#define l first
#define r second
ipair operator+(ipair a,ipair b){return{a.l+b.l,a.r+b.r};}
ipair operator-(ipair a,ipair b){return{a.l-b.l,a.r-b.r};}
int operator^(ipair a,ipair b){return a.l*b.r-a.r*b.l;}

signed main(){
  int T;cin>>T;
  while(T--){
    ipair p1,p2,p3,u1,u2,u3;
    cin>>p1.l>>p1.r>>p2.l>>p2.r>>p3.l>>p3.r;
    cin>>u1.l>>u1.r>>u2.l>>u2.r>>u3.l>>u3.r;
    p1=p1-p2,p3=p3-p2,u1=u1-p2,u2=u2-p2,u3=u3-p2;
    fn(ipair,unmap,ipair u){
      int den=p1^p3,n1=u^p3,n3=p1^u;
      if(n1%den||n3%den)return{INF,INF};
      return{n1/den,n3/den};
    };
    fn(bool,valid,ipair x,int u){return x.l!=INF&&x.r!=INF&&(x.r-x.l+INF)%3==u;};
    ipair x1=unmap(u1),x2=unmap(u2),x3=unmap(u3);
    if(valid(x1,2)&&valid(x2,0)&&valid(x3,1)){
      auto x=vnew(0,{x1,x2,x3});
      sort(x.begin(),x.end());
      auto a=x[0],b=x[1],c=x[2];
      ipair b1{a.l,a.r+1},c1{a.l+1,a.r};
      ipair b2{a.l+1,a.r-1},c2{a.l+1,a.r};
      if(b==b1&&c==c1||b==b2&&c==c2){
        printf("Yes\n");
        continue;
      }
    }
    printf("No\n");
  }
}
