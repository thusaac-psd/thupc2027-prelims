#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
int T;
#define pi pair<int,int>
#define fi first
#define se second
pi flp(pi x,pi y,pi z){
  return {y.fi+z.fi-x.fi,y.se+z.se-x.se};
}
void out(pi x){
  cout<<x.fi<<' '<<x.se<<'\n';
}
int flg;
int exgcd(int a,int b,int &x,int &y){
    if(!b){x=1;y=0;return a;}
    int d=exgcd(b,a%b,y,x);
    y-=a/b*x;
    return d;
}//https://www.luogu.com.cn/record/304976185
pi chk(int x,int d1,int d2,int y){
  y-=x;
  int x1,x2,d=exgcd(d1,d2,x1,x2);
  int g=y/d;
  if(y%d) return {flg=0,0};
  return {x1*g,x2*g};
}
pi a[3],b[3];
bool check(){
  pi x=flp(a[0],a[1],a[2]),y=flp(a[1],a[2],x),z=flp(x,a[2],y);
//  cout<<"point\n";
//  out(a[0]),out(x),out(z);
//  cout<<"A\n";
//  rep(i,0,2) out(a[i]);
//  cout<<"B\n";
//  rep(i,0,2) out(b[i]);
  flg=1;
  int A=z.fi-a[0].fi,B=x.fi-a[0].fi,C=b[0].fi-a[0].fi;
  int D=z.se-a[0].se,E=x.se-a[0].se,F=b[0].se-a[0].se;
//  cout <<"sol\n";
//  cout <<A<<" "<<B<<" "<<C<<"\n";
//  cout <<D<<" "<<E<<" "<<F<<"\n";
  if(A*E==B*D&&(A*F!=C*D)) return 0;
  if(B*D-A*E!=0){
      if(((D*C-A*F)%(abs(B*D-A*E)))!=0) return 0;
      else return 1;
  }
  else{
      int ppp=__gcd(A,B);
      return (C%ppp==0);
  }
}
double tmpa[5],tmpb[5];
double dis(int p,int q,int pp,int qq){
    return ((p-pp)*(p-pp)+(q-qq)*(q-qq));
}
signed main(){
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
    //cout <<res<<" ";
    for(int i=0;i<3;i++){
        tmpa[i]=dis(a[i].fi,a[i].se,a[(i+1)%3].fi,a[(i+1)%3].se);
        tmpb[i]=dis(b[i].fi,b[i].se,b[(i+1)%3].fi,b[(i+1)%3].se);
    }
    sort(tmpa,tmpa+3); sort(tmpb,tmpb+3);
    for(int i=0;i<3;i++)
	{
		if(tmpa[i]!=tmpb[i]) res=0;
	}
    cout <<(res?"Yes\n":"No\n");
  }
  return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1
*/