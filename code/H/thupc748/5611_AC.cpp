#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) printf(__VA_ARGS__)
#define edebug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) 42
#define edebug(...) 42
#endif
#define int ll
#define rep(i, x, y) for(int i = x; i <= y; ++i)
#define nrep(i, x, y) for(int i = x; i >= y; --i)
#define ll long long
#define pii std::pair<int,int>
#define pb emplace_back
#define fi first
#define se second
template <class T> 
inline void ckmax(T &a, T b) {
  if(a < b) a = b;
}
template <class T> 
inline void ckmin(T &a, T b) {
  if(a > b) a = b;
}
auto rt_YES = []{puts("YES");};
auto rt_Yes = []{puts("Yes");};
auto rt_NO = []{puts("NO");};
auto rt_No = []{puts("No");};
namespace IO {
#define isdigit(x) (x >= '0' && x <= '9')
  inline char gc() {
    return getchar();
  }
  inline bool blank(char ch) {
    return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t';
  }
  template <class T>
  inline void read(T &x) {
    double tmp = 1;
    bool sign = 0;
    x = 0;
    char ch = gc();
    for(; !isdigit(ch); ch = gc())
      if(ch == '-') sign = 1;
    for(; isdigit(ch); ch = gc())
      x = x * 10 + (ch - '0');
    if(ch == '.')
      for(ch = gc(); isdigit(ch); ch = gc())
        tmp /= 10.0, x += tmp * (ch - '0');
    if(sign) x = -x;
  }
  inline void read(char *s) {
    char ch = gc();
    for(; blank(ch); ch = gc());
    for(; !blank(ch); ch = gc())
      *s++ = ch;
    *s = 0;
  }
  inline void read(char &c) {
    for(c = gc(); blank(c); c = gc());
  }
  inline void push(const char &c) {
    putchar(c);
  }
  template <class T>
  inline void print(T x) {
    if(x < 0) {
      x = -x;
      push('-');
    }
    static T sta[35];
    T top = 0;
    do {
      sta[top++] = x % 10;
      x /= 10;
    } while(x);
    while(top)
      push(sta[--top] + '0');
  }
  template <class T>
  inline void print(T x, char lastChar) {
    print(x);
    push(lastChar);
  }
}
using namespace IO;

int a[2000010],b[2000010];
int A[2000010];
std::vector<int>e[2000010];
void dfs1(int u,int fa){
  for(int i:e[u])if(i!=fa){
    dfs1(i,u);ckmax(a[u],a[i]),ckmax(b[u],b[i]);
  }
  int now=a[u]-b[u];
  if(now<A[u])a[u]+=(A[u]-now);
  else b[u]+=(now-A[u]);
  // debug("dfs %lld %lld %lld\n",u,a[u],b[u]);
}
int ans;
void dfs2(int u,int fa,int upa,int upb){
  // debug("dfs2 %lld %lld %lld %lld\n",u,fa,upa,upb);fflush(stdout);
  ckmin(ans,std::max(upa,a[u])+std::max(upb,b[u]));
  int N=e[u].size();
  std::vector<int>prea(N),preb(N),sufa(N),sufb(N);
  int i=0;
  for(int j:e[u])if(j!=fa){
    prea[i]=sufa[i]=a[j];
    preb[i]=sufb[i]=b[j];
    ++i;
  }
  rep(i,1,N-1)ckmax(prea[i],prea[i-1]),ckmax(preb[i],preb[i-1]);
  nrep(i,N-2,0)ckmax(sufa[i],sufa[i+1]),ckmax(sufb[i],sufb[i+1]);
  int AM=upa,BM=upb;
  if(N)ckmax(AM,prea[N-1]),ckmax(BM,preb[N-1]);
  ckmin(ans,AM+BM+labs(AM-BM-A[u]));
  i=0;
  for(int j:e[u])if(j!=fa){
    AM=upa;if(i)ckmax(AM,prea[i-1]);if(i!=N-1)ckmax(AM,sufa[i+1]);
    BM=upb;if(i)ckmax(BM,preb[i-1]);if(i!=N-1)ckmax(BM,sufb[i+1]);
    int now=AM-BM;
    if(now<A[u])dfs2(j,u,AM+(A[u]-now),BM);
    else dfs2(j,u,AM,BM+(now-A[u]));
    ++i;
  }
}
void solve(){
  ans=1e18;
  int n;read(n);rep(i,1,n)a[i]=b[i]=0,e[i].clear();
  rep(i,1,n)read(A[i]);
  rep(i,1,n-1){
    int u,v;read(u),read(v);
    e[u].pb(v),e[v].pb(u);
  }
  dfs1(1,0);
  edebug("$");
  dfs2(1,0,0,0);
  print(ans,'\n');
}

signed main() {
  clock_t c1 = clock();
#ifdef LOCAL
  freopen("in.in", "r", stdin);
  freopen("out.out", "w", stdout);
#endif
//------------------------------------------------------------------

  int t;read(t);while(t--)solve();

//------------------------------------------------------------------
end:
  std::cerr << "Time : " << clock() - c1 << " ms" << std::endl;
  return 0;
}