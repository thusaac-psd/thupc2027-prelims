#include <bits/stdc++.h>
#define rep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i <= i##ABRACADABRA; i++)
#define drep(i, a, b) for (int i = (a), i##ABRACADABRA = (b); i >= i##ABRACADABRA; i--)
using namespace std;
using ll = long long;
using lll = __int128;

lll exgcd(lll a, lll b, lll &x, lll &y) {
  if (!b) {
    x = 1;
    y = 0;
    return a;
  }
  lll d = exgcd(b, a % b, x, y);
  lll t = x;
  x = y;
  y = t - (a / b) * y;
  return d;
}

ll X[6],Y[6],x[6],y[6];
void op(int i){
  X[i]*=-1,Y[i]*=-1;
  rep(j,0,2)if (j^i)X[i]+=X[j],Y[i]+=Y[j];
}
bool test(){
  if (X[0]-X[1]!=X[3]-X[4])return 0;
  if (X[1]-X[2]!=X[4]-X[5])return 0;
  if (Y[0]-Y[1]!=Y[3]-Y[4])return 0;
  if (Y[1]-Y[2]!=Y[4]-Y[5])return 0;
  lll mx=X[1]+X[2]-2*X[0],my=Y[1]+Y[2]-2*Y[0];
  lll nx=2*X[2]-X[1]-X[0],ny=2*Y[2]-Y[1]-Y[0];
  lll rx=X[3]-X[0],ry=Y[3]-Y[0];
  if (!rx&&!ry)return 1;
  // cout<<(ll)mx<<' '<<(ll)nx<<' '<<(ll)rx<<'\n';
  // cout<<(ll)my<<' '<<(ll)ny<<' '<<(ll)ry<<'\n';
  lll p,q,d=exgcd(mx<0?-mx:mx,nx<0?-nx:nx,p,q);
  if (!d)return 0;
  if (rx%d)return 0;
  if (mx<0)p=-p;
  if (nx<0)q=-q;
  // cout<<(ll)p<<' '<<(ll)q<<'\n';
  p*=rx/d,q*=rx/d;
  // cout<<(ll)d<<' '<<(ll)p<<' '<<(ll)q<<'\n';
  auto chk=[&](lll p2,lll q2)->int{
    if (p*my+q*ny==ry)return 1;
    if (p2*my+q2*ny==ry)return 1;
    // cout<<p*my+q*ny<<' '<<p2*my+q2*ny<<' '<<ry<<'\n';
    lll dif=(p-p2)*my+(q-q2)*ny;
    if (!dif)return 0;
    lll need=p*my+q*ny-ry;
    return need%dif==0;
  };
  lll p2=p+nx/d,q2=q-mx/d;
  // cout<<p2<<' '<<q2<<'\n';
  if (chk(p2,q2))return 1;
  p2=p-nx/d,q2=q+mx/d;
  // cout<<p2<<' '<<q2<<'\n';
  return chk(p2,q2);
}

void solve(){
  rep(i,0,5)scanf("%lld%lld",&X[i],&Y[i]);
  if (test()){
    puts("yes");
    return ;
  }
  // return ;
  int p[3]={0,1,2};
  do{
    rep(i,0,2)x[i]=X[i],y[i]=Y[i];
    rep(o,0,2){
      op(p[o]);
      if (test()){
        puts("Yes");
        return ;
      }
    }
    rep(i,0,2)X[i]=x[i],Y[i]=y[i];
  }while (next_permutation(p,p+3));
  puts("No");
}

int main() {
  int tt;
  scanf("%d",&tt);
  while (tt--)solve();
  return 0;
}