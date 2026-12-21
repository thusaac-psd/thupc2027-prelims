#include<bits/stdc++.h>
using namespace std;
bool MED;
template<typename T>inline void read(T&x){
  x=0;bool f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}

#define ll long long
#define ull unsigned long long
#define db double
#define ld long double
#define pb push_back
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define fi first
#define se second
#define SZ(vec) (int)((vec).size())
#define all(vec) (vec).begin(),(vec).end()

template<typename T,typename U>inline void cmax(T&x, U y){if(y>x)x=y;}
template<typename T,typename U>inline void cmin(T&x, U y){if(y<x)x=y;}

// const ll mod=;
// template<typename T,typename U>inline void add(T&x, U y){x+=y;if(x>=mod)x-=mod;}
// template<typename T,typename U>inline void dec(T&x, U y){x-=y;if(x<0)x+=mod;}
// template<typename T,typename U>inline void mul(T&x, U y){x=x*y%mod;}

struct point{
  ll x,y;
};

inline point operator+(const point&a,const point&b){
  return (point){a.x+b.x,a.y+b.y};
}
inline point operator-(const point&a,const point&b){
  return (point){a.x-b.x,a.y-b.y};
}
inline bool operator==(const point&a,const point&b){
  return a.x==b.x&&a.y==b.y;
}

point p[4],q[4];

int f(){
    
  point i=p[0]-p[2];
  point j=p[0]-p[1];

  // for(int i=0;i<3;++i)printf("(%lld,%lld)\n",p[i].x,p[i].y);
  // for(int i=0;i<3;++i)printf("(%lld,%lld)\n",q[i].x,q[i].y);

  for(int k=0;k<3;++k){

    // printf("%d-> %d\n",0,k);
    point d=q[k]-p[0];

    if((d.x*j.y-d.y*j.x)%(i.x*j.y-i.y*j.x)==0&&(d.x*i.y-d.y*i.x)%(j.x*i.y-j.y*i.x)==0){
      ll a=(d.x*j.y-d.y*j.x)/(i.x*j.y-i.y*j.x);
      ll b=(d.x*i.y-d.y*i.x)/(j.x*i.y-j.y*i.x);

      // printf("d : (%lld,%lld) (%lld,%lld) (%lld,%lld)\n",d.x,d.y,i.x,i.y,j.x,j.y);
      // printf("(%lld,%lld)\n",a,b);

      int ix=(a%3+3)%3,iy=(b%3+3)%3;
      int del=(ix-iy+3)%3;

      if(del==k){
        if(p[1]+d==q[(del+1)%3]&&p[2]+d==q[(del+2)%3]){
          return 1;
        }
      }
    }
  }

  return 0;
}

void solve(){
  
  for(int i=0;i<3;++i)read(p[i].x),read(p[i].y);
  for(int i=0;i<3;++i)read(q[i].x),read(q[i].y);

  if(f()){puts("YES");return;}
  p[2].x=p[0].x+p[1].x-p[2].x,p[2].y=p[0].y+p[1].y-p[2].y;
  if(f()){puts("YES");return;}

  puts("NO");

}

bool MST;
int main(){
  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
  int T;read(T);while(T--)solve();

  return 0;
}