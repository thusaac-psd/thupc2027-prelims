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
pi dec(pi x,pi y){
  return {y.fi-x.fi,y.se-x.se};
}
ll dis(pi x,pi y){
  return (x.fi-y.fi)*(x.fi-y.fi)+(x.se-y.se)*(x.se-y.se);
}
void out(pi x){
  cout<<x.fi<<' '<<x.se<<'\n';
}
ll exgcd(ll a,ll b,ll &x,ll &y){
	if(!b){x=1;y=0;return a;}
	ll d=exgcd(b,a%b,y,x);
	y-=a/b*x;
	return d;
}//https://www.luogu.com.cn/record/304976185
bool chk(pi x1,pi x2,pi y){
  auto [u,v]=x1;
  auto [p,q]=x2;
  auto [r,s]=y;
  // cout<<"chk "<<u<<' '<<v<<' '<<p<<' '<<q<<' '<<r<<' '<<s<<'\n';
  ll a0,b0,d=exgcd(u,p,a0,b0);
  if(r%d) return 0;
  a0*=r/d,b0*=r/d;
  ll d0=p/d,d1=u/d;
  s-=a0*v+b0*q;
  v=v*d0-d1*q;
  // cout<<v<<' '<<s<<' ';
  // cout<<"res: "<<(v?s%v==0:!s)<<'\n';
  return v?s%v==0:!s;
}
pi a[3],b[3];
bool check(){
  pi x=flp(a[0],a[1],a[2]),y=flp(a[1],a[2],x),z=flp(x,a[2],y);
  // cout<<"point\n";
  // out(a[0]),out(x),out(z),out(b[0]);
  return chk(dec(z,x),dec(x,a[0]),dec(b[0],a[0]));
}
ll di[3],dst[3];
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
      di[i]=dis(a[0],a[1]);
      dst[i]=dis(b[0],b[1]);
    }
    sort(di,di+3);
    sort(dst,dst+3);
    rep(i,0,2) if(di[i]!=dst[i]) res=0;
    cout<<(res?"Yes\n":"No\n");
  }
  return 0;
}
/*
1
0 0 3 0 0 2
3 2 6 2 3 4
*/