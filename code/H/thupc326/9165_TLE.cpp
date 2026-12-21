#include<bits/stdc++.h>
using namespace std;
#define N 2000005
#define lxl long long
struct fib_search {
  using u64 = unsigned long long;

  static constexpr int kL = 93;

  u64 f[kL];

  fib_search() {
    f[0] = f[1] = 1;
    for (int i = 2; i < kL; ++i) {
      f[i] = f[i - 1] + f[i - 2];
    }
  }
  template <typename U, typename T>
  inline auto find_max(U l, U r, T g) const {
    if (r - l <= 2) {
      auto ans = make_pair(g(l), l);
      for (U i = l + 1; i <= r; ++i) {
        ans = max(ans, make_pair(g(i), i));
      }
      return ans;
    }
    int k = lower_bound(f, f + kL, r - l) - f;
    U m0 = l + f[k - 2], m1 = l + f[k - 1];
    for (auto v0 = g(m0), v1 = g(m1);;) {
      if (v0 > v1) {
        r = m1;
        if (r - l <= 2) {
          return max(make_pair(g(l), l), make_pair(v0, m0));
        }
        m1 = m0, v1 = v0, --k, v0 = g(m0 = l + f[k - 2]);
      } else {
        l = m0;
        if (r - l <= 2) {
          return max(make_pair(g(r), r), make_pair(v1, m1));
        }
        if (r - l <= f[k - 2]) {
          k -= 2, v0 = g(m0 = l + f[k - 2]);
        } else {
          m0 = m1, v0 = v1, --k, v1 = g(m1 = l + f[k - 1]);
        }
      }
    }
  }
};
fib_search fib;
char buf[N], *p1, *p2;
#define gc (p1==p2&&(p2=(p1=buf)+fread(buf,1,N,stdin),p1==p2)?EOF:*p1++)
template <typename T> inline void rd(T &x) {
	x = 0; char c = 0, f = 0; while (c < '0' || c > '9') f |= (c = gc) == '-';
	while (c >= '0' && c <= '9') x = x * 10 - '0' + c, c = gc; if (f) x = -x;
}
namespace lzz
{
	lxl ans;
	int T,n; lxl a[N];
	basic_string<int>q[N];
	void init(int u,int fa,lxl hv)
	{
		a[u]+=hv,hv+=-a[u];
//		cout<<"##"<<u<<" "<<a[u]<<endl;
		for(int v:q[u])if(v^fa)init(v,u,hv);
	}
	pair<lxl,lxl>dfs(int u,int fa,lxl x,lxl y)
	{
		lxl ux=0,uy=0;
		for(int v:q[u])
		{
			if(v^fa)
			{
				pair<lxl,lxl>now=dfs(v,u,x+((a[u]>0)?a[u]:0),y+((a[u]<0)?-a[u]:0));
				ux=max(ux,now.first),uy=max(uy,now.second);
			}
		}
		x-=ux,y-=uy;
		lxl now=a[u];
		if(x<0)now+=x,ux+=x; if(y<0)now-=y,uy+=y;//必须由他提供 
//		cout<<"!!"<<u<<" "<<a[u]<<" "<<x<<" "<<" "<<y<<" "<<ux<<" "<<uy<<endl;
		if(now>0)
		{
			if(y>0)
			{
				lxl c=min(now,y);
				ans-=c,uy+=c;
			}
		}
		else
		{
			if(x>0)
			{
				lxl c=min(-now,x);
				ans-=c,ux+=c;
			}
		}return {ux,uy};
	}
	void clr()
	{
		for(int i=1;i<=n;i++)q[i].clear();
	}
	lxl ask(lxl x)
	{
		ans=2*abs(x); for(int i=1;i<=n;i++)ans+=abs(a[i]); 
//		cout<<"!!"<<ans<<endl;
		dfs(1,0,x,x);
		return -ans;
	}
	int main()
	{
//		freopen("1.in","r",stdin);
		rd(T);
		while(T--)
		{
			clr(),rd(n);
			for(int i=1;i<=n;i++)rd(a[i]);
			for(int i=2,x,y;i<=n;i++)rd(x),rd(y),q[x]+=y,q[y]+=x;
			init(1,0,0);
			cout << -fib.find_max(0, (int)1e9, ask).first << '\n';
		}
		
		return 0;
	}
}
signed main()
{
	return lzz::main();
}
/*
1
4
0 1 1 1
1 2
1 3
1 4

1
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4

1
3
2 -1 2
1 2
2 3
*/