#include <algorithm>
#include <set>
#include <vector>
#include <iostream>
#include <cassert>
#include <map>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int,int> Pii;
typedef double db;
#define mp make_pair
#define pb push_back
#define rep(i,a,b) for(int i=a,i##end=b;i<=i##end;++i)
#define drep(i,a,b) for(int i=a,i##end=b;i>=i##end;--i)
template <class T> inline void cmax(T &a, T b){((a<b)&&(a=b)); }
template <class T> inline void cmin(T &a, T b){((a>b)&&(a=b)); }

// char buf[200000], *p1, *p2;
// #define getchar() (((p1==p2)&&(p2=(p1=buf)+fread(buf,1,200000,stdin))),*p1++)
template <class T = int> T rd() {
	T s = 0; int f = 0; char c;
	while(c = getchar(), c < 48) f = c == '-';
	do s = s * 10 + (c - 48);
	while(c = getchar(), c > 47);
	return f ? -s : s;
}


const int N = 2e5 + 10, P = 998244353;

#define Mod1(x) ((x>=P)&&(x-=P))
#define Mod2(x) ((x<0)&&(x+=P))
void add(int &a, int b) {
	a += b, Mod1(a);
}
void dec(int &a, int b) {
	a -= b, Mod2(a);
}
void add(int &a, int b, int c) {
	a = (a + 1ll * b * c) % P;
}

int n;
ll a[N];
map <ll, Pii> M;
vector <int> pos[60][60];
ll cnt[60][60], cur[60][60];
ll cr[60][60], cu[60][60];

int ansc;
int A[N],B[N],C[N];

ll gcd(ll x, ll y) {
	return y == 0? x : gcd(y, x%y);
}

int main() {
	rep(_,1,rd()) {
		n=rd();
		M.clear();
		ll mi = 0, sum = 0;
		rep(i,1,n) {
			a[i]=rd<ll>();
		   	mi = gcd(a[i], mi);
			sum += a[i];
		}
		// mi = 1;
		M.clear();
		for(int i = 0; i <= 60; ++i) {
			ll x = mi;
			for(int j = 0; j <= 60; ++j) {
				M[x] = mp(i,j);
				cnt[i][j] = cr[i][j] = cu[i][j] = cur[i][j]=0;
				pos[i][j].clear();
				x *= 3;
				if(x > sum) break;
			}
			mi = mi * 2;
			if(mi > sum) break;
		}
		int flag = M.count(sum) > 0;
		for(int i = 1; i <= n; ++i) {
			// printf("%lld %d %d\n", a[i], M[a[i]].first,M[a[i]].second);
			if(!M.count(a[i])) {
				flag = 0;
				break;
			}
			auto [x,y]=M[a[i]];
			cnt[x][y]++, pos[x][y].pb(i);
		}
		if(!flag) {
			puts("no");
			continue;
		}
		auto [R, U] = M[sum];
		cur[R][U] = 1;
		// R * 2 U * 3
		for(int r = R; r >= 0 && flag; --r) {
			ll need = 0;
			for(int u = 0; u <= U; ++u) {
				ll delta = cnt[r][u] - cur[r][u];
				if(need > 0) {
					cu[r][u - 1] = need;
					// printf("probe u %d %d, %d\n", r, u, need);
				}
				ll next_need = (max(0ll, need + delta) + 2) / 3;
				cur[r][u] += 3 * next_need - need;
				// printf("need %d %d, %d, cur=%d\n", r, u, next_need, cur[r][u]);
				need = next_need;
				
				// probe down
				delta = cur[r][u] - cnt[r][u];
				assert(delta >= 0);
				if(delta > 0) {
					// printf("probe r %d %d, %d\n", r, u, delta);
					if(r == 0) {
						flag = 0;
						break;
					}
					cur[r-1][u] = delta * 2;
					cr[r-1][u] = delta;
				}
			}
			if(need > 0) {
				flag = 0;
				break;
			}
		}
		if(!flag) {
			puts("no");
			continue;
		}
		ansc=0;
		for(int r = 0; r <= R; ++r) {
			for(int u = 0; u <= U; ++u) {
				while(cu[r][u]--) {
					int a = pos[r][u].back();  pos[r][u].pop_back();
					int b = pos[r][u].back();  pos[r][u].pop_back();
					int c = pos[r][u].back();  pos[r][u].pop_back();
					++ansc;
					A[ansc] = a;
					B[ansc] = b;
					C[ansc] = c;
					pos[r][u+1].push_back(min(a,min(b,c)));
				}
				while(cr[r][u]--) {
					int a = pos[r][u].back();  pos[r][u].pop_back();
					int b = pos[r][u].back();  pos[r][u].pop_back();
					++ansc;
					A[ansc] = a;
					B[ansc] = b;
					C[ansc] = 0;
					pos[r+1][u].push_back(min(a,b));
				}
			}
		}
		printf("yes\n%d\n", ansc);
		for(int i = 1; i <= ansc;++i) if(C[i]) printf("3 %d %d %d\n", A[i],B[i],C[i]);
		else printf("2 %d %d\n", A[i], B[i]);
	}
}


