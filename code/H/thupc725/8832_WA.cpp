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

const int N=4e6+5;
const ll inf=2e18;

int cnt,head[N],nxt[N],to[N];
inline void adde(int u,int v){
  nxt[++cnt]=head[u];
  to[cnt]=v,head[u]=cnt;
}

ll a[N],res;
int n;

struct DSU{
  int fa[N];
  ll val[N];
  void init(int n){
    for(int i=1;i<=n;++i)fa[i]=i,val[i]=max(a[i],0ll);
  }
  int find(int x){
    if(fa[x]!=x)fa[x]=find(fa[x]);
    return fa[x];
  }
  void mg(int u,int v){
    fa[find(u)]=find(v);
  }
} dsu;

int ord[N],vis[N];

void cc(){

  dsu.init(n);
  for(int i=1;i<=n;++i)ord[i]=i,vis[i]=0;
  sort(ord+1,ord+n+1,[&](const int&i,const int&j){
    return a[i]>a[j];
  });

  for(int c=1;c<=n;++c){
    int u=ord[c];

    int d=0;
    vis[u]=1;

    if(a[u]>0)
      res+=a[u];

    for(int i=head[u];i;i=nxt[i]){
      int v=to[i];
      if(vis[v]){
        d++;

        if(a[u]>0)
          res-=a[u];
      }
    }


    if(d>2){
      ll minn=inf;
      for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(vis[v]){
          int fv=dsu.find(v);
          cmin(minn,dsu.val[fv]);
          dsu.mg(fv,u);
        }
      }
      res-=(minn-max(a[u],0ll))*(d-2);
      dsu.val[u]=minn;
    }

    // printf("upd %d %d %lld\n",u,d,res);
  }

}

void solve(){
  read(n);
  for(int i=1;i<=n;++i)read(a[i]);

  cnt=0;
  for(int i=1;i<=n;++i)head[i]=0;

  for(int i=1;i<n;++i){
    int u,v;read(u),read(v);
    adde(u,v),adde(v,u);
  }

  res=0;
  cc();
  for(int i=1;i<=n;++i)a[i]=-a[i];
  cc();
  printf("%lld\n",res);
}

bool MST;
int main(){
  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
  // freopen("x.in","r",stdin);

  int T;read(T);while(T--)solve();

  return 0;
}