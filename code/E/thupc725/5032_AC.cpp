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

#define FLUSH fflush(stdout)

const int N=2e5+5;

int n,m;

PII b[N];
map<PII,int> mp;

inline int gmid(int l,int r){
  if(l==r)return l;

  return l+(1<<__lg(r-l))-1;
}

void build(int l,int r){
  if(r-l+1<=2)return;
  int mid=gmid(l,r);
  
  int lmid=gmid(l,mid),rmid=gmid(mid+1,r);
  b[++m]={lmid+1,rmid},mp[{lmid+1,rmid}]=m;

  build(l,mid),build(mid+1,r);
}

char s[N];
void sol(int l,int r,int o){

  // printf("sol %d %d %d\n",l,r,o);

  if(r-l+1<=2){
    printf("%d\n",o?l:r),FLUSH;
    exit(0);
  }
  int mid=gmid(l,r);
  int lmid=gmid(l,mid),rmid=gmid(mid+1,r);
  
  int q=s[mp[{lmid+1,rmid}]]=='1';

  if(o&&q)sol(l,mid,0);
  if(o&&!q)sol(l,mid,1);
  if(!o&&q)sol(mid+1,r,1);
  if(!o&&!q)sol(mid+1,r,0);

}


bool MST;
int main(){
  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
  read(n);
  
  b[m=1]={1,gmid(1,n)},mp[{1,gmid(1,n)}]=1;

  build(1,n);

  printf("%d\n",m);
  for(int i=1;i<=m;++i)
    printf("%d %d\n",b[i].fi,b[i].se);
  
  FLUSH;
  scanf("%s",s+1);

  sol(1,n,s[1]=='1');

  return 0;
}