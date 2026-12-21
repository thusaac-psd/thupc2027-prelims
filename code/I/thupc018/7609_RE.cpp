#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
int T;
#define pi pair<ll,ll>
#define fi first
#define se second
pi flp(pi x,pi y,pi z){
  return {y.fi+z.fi-x.fi,y.se+z.se-x.se};
}
ll dis(pi x,pi y){
  return (x.fi-y.fi)*(x.fi-y.fi)+(x.se-y.se)*(x.se-y.se);
}
void out(pi x){
  cout<<x.fi<<' '<<x.se<<'\n';
}
int flg;
ll exgcd(ll a,ll b,ll &x,ll &y){
    if(!b){x=1;y=0;return a;}
    ll d=exgcd(b,a%b,y,x);
    y-=a/b*x;
    return d;
}//https://www.luogu.com.cn/record/304976185
pi chk(ll x,ll d1,ll d2,ll y){
  y-=x;
  ll x1,x2,d=exgcd(d1,d2,x1,x2),g=y/d;
  if(y%d) return {flg=0,0};
  return {x1*g,x2*g};
}
pi a[3],b[3];
bool check(){
  pi x=flp(a[0],a[1],a[2]),y=flp(a[1],a[2],x),z=flp(x,a[2],y);
  flg=1;
  pi x1=chk(a[0].fi,z.fi-a[0].fi,x.fi-a[0].fi,b[0].fi);
  pi x2=chk(a[0].se,z.se-a[0].se,x.se-a[0].se,b[0].se);
  if(!flg) return 0;
  if(x1!=x2){
      int dis=x2.fi-x1.fi;
      dis=dis*(z.fi-a[0].fi);
      if(dis%(x.se-a[0].se)) return 0;
      int have=dis/(x.se-a[0].se);
      x1.fi=x2.fi;
      x2.se+=have;
  }
  return x1==x2&&dis(a[0],a[1])==dis(b[0],b[1]);
}
int main(){
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  cin>>T;
  while(T--){
    rep(i,0,2) cin>>a[i].fi>>a[i].se;
    rep(i,0,2) cin>>b[i].fi>>b[i].se;
    int res=1;
    rep(i,0,2){
      res&=check();
      rep(j,0,1) swap(a[j],a[j+1]),swap(b[j],b[j+1]);
    }
    cout<<(res?"Yes\n":"No\n");
  }
  return 0;
}