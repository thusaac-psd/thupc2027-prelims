#include<bits/stdc++.h>
using namespace std;
#define fileio(name) (freopen(name".in","r",stdin),freopen(name".out","w",stdout))
#define int long long
#define y1 ylc
#define ull unsigned ll
#define pii pair<int,int>
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define mod 1000000007
#define N 100000005
template<class T>inline void rd(T& x){
  int f=1;x=0;int k=getchar();
  for(;k<'0'||k>'9';k=getchar())if(k=='-')f=-1;
  for(;'0'<=k&&k<='9';k=getchar())x=x*10+k-'0';
  x*=f;
}
int t;
int x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3;
inline int rightx(int x){return x+(x2-x1);}
inline int righty(int y){return y+(y2-y1);}
inline int leftx(int x){return x-(x2-x1);}
inline int lefty(int y){return y-(y2-y1);}
inline int leftupx(int x){return x-(x2-x3);}
inline int leftupy(int y){return y-(y2-y3);}
inline int rightupx(int x){return leftupx(rightx(x));}
inline int rightupy(int y){return leftupy(righty(y));}
inline int leftdx(int x){return x-(x3-x1);}
inline int leftdy(int y){return y-(y3-y1);}
inline int rightdx(int x){return rightx(leftdx(x));}
inline int rightdy(int y){return righty(leftdy(y));}
bool checkd(int dx,int dy){
  bool c1=false,c2=false,c3=false;
  c1=(dx==0)?(u1==x1):((u1-x1)%dx==0);
  c2=(dy==0)?(v1==y1):((v1-y1)%dy==0);
  c3=(dx==0||dy==0)?true:((u1-x1)/dx==(v1-y1)/dy);
  return (c1&&c2&&c3);
}
bool check1(){
  int dx1=(x3+x2-2*x1),dy1=(y3+y2-2*y1),
      dx2=(2*x3-x2-x1),dy2=(2*y3-y2-y1),
      dx3=(2*x2-x3-x1),dy3=(2*y2-y3-y1);
  if(checkd(dx1,dy1))return true;
  if(checkd(dx2,dy2))return true;
  if(checkd(dx3,dy3))return true;
  return false;
}
bool check(){
  if(check1()){
    int dsx1=leftupx(u1),dsy1=leftupy(v1),
        dsx2=rightx(u1),dsy2=righty(v1),
        dsx3=leftdx(u1),dsy3=leftdy(v1);
    if(u2==dsx1&&v2==dsy1){
      int dtx1=leftdx(u2),dty1=leftdy(v2),
          dtx2=rightx(u2),dty2=righty(v2);
      if(u3==dtx1&&v3==dty1)return true;
      if(u3==dtx2&&v3==dty2)return true;
    }
    if(u2==dsx2&&v2==dsy2){
      int dtx1=leftupx(u2),dty1=leftupy(v2),
          dtx2=leftdx(u2),dty2=leftdy(v2);
      if(u3==dtx1&&v3==dty1)return true;
      if(u3==dtx2&&v3==dty2)return true;
    }
    if(u2==dsx3&&v2==dsy3){
      int dtx1=leftupx(u2),dty1=leftupy(v2),
          dtx2=rightx(u2),dty2=righty(v2);
      if(u3==dtx1&&v3==dty1)return true;
      if(u3==dtx2&&v3==dty2)return true;
    }
  }
  return false;
}
signed main(){
  rd(t);
  while(t--){
    rd(x1),rd(y1),rd(x2),rd(y2),rd(x3),rd(y3);
    rd(u1),rd(v1),rd(u2),rd(v2),rd(u3),rd(v3);
    if(check())printf("Yes\n");
    else printf("No\n");
  }
  return 0;
}