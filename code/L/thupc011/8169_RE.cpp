#include <algorithm>
#include <set>
#include <vector>
#include <iostream>
#include <cassert>
#include <cstring>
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


const int N = 2e3 + 10, P = 1e9 + 7;

#define Mod1(x) ((x>=P)&&(x-=P))
#define Mod2(x) ((x<0)&&(x+=P))

int n,k;
vector <int> G[N];
int a[N], ans, h[N], b[N];
int dist[N], valid[N], rt, F[N], all[N];
int pow2[N];

struct BIT {
	int s[N];
	void add(int p, int x) {
		// printf("BIT: add %d %d\n", p, x);
		// printf("BIT: %d\n", s[7]);
		while(p<=n)s[p]+=x,p+=p&-p;
		// printf("BIT: %d\n", s[7]);
	}
	int query(int p) {
		int res=0;
		// printf("BIT: query %d %d\n", p, s[p]);
		while(p) res += s[p],p-=p&-p;
		return res;
	}
	void reset() {
		memset(s,0,(n+1)<<2);
	}
} T;

int flt[N], fgt[N];
int L[N],R[N], chain[N], fdd[N],fdd1[N],dfn;

void dfs(int u, int f) {
	L[u]=++dfn;
	valid[u] = dist[u] + k == abs(a[u] - a[rt]);
	chain[dist[u]] = u;
	// printf("rt=%d, u=%d, valid[u]=%d,dist=%d, delta=%d\n", rt, u, int(valid[u]), dist[u], abs(a[u]-a[rt]));
	ans += valid[u] && u > rt, Mod1(ans);
	if(k == 0) {
		if(b[u] > b[rt] && valid[u]) {
			int c = T.query(b[u] - 1);
			// printf("k0: %d %d b=%d, c=%d\n", rt, u, b[u], c);
			ans += pow2[c] - 1, Mod1(ans);
			T.add(b[u],1);
		}
	}
	int flag = k < 0 && k % 2 == 0;
	int dd = - k / 2;
	if(dist[u] >= dd) {
		fdd[u] = chain[dist[u]-dd];
		fdd1[u] = chain[dist[u]-dd+1];
	}
	flt[u] = fgt[u] = 0;
	for(int v: G[u]) if(v != f) {
		dist[v] = dist[u] + 1;
		dfs(v, u);
		/*if(flag && dist[u] == dd) {
			printf("rt=%d, u=%d, lt=%d,gt=%d,alt=%d,agt=%d\n", rt, u, flt[u],fgt[u],flt[v],fgt[v]);
			ans = (ans + flt[v] * fgt[u] + fgt[v] * flt[u]) % P;
		}*/
		flt[u] += flt[v];
		fgt[u] += fgt[v];
	}
	if(flag && valid[u]) {
		if(b[u] < b[rt]) flt[u]++;
		else fgt[u]++;
	}
	if(k == 0) {
		if(b[u] > b[rt] && valid[u]) {
			T.add(b[u], -1);
		}
	}
	R[u] = dfn;
}

int hc[N], I[N];

int main() {
	rep(i,*pow2=1,N-1) pow2[i]=pow2[i-1]*2%P;
	rep(_,1,rd()) {
		n=rd(),k=rd();
		rep(i,1,n) G[i].clear();
		rep(i,2,n) {
			int u=rd(),v=rd();
			G[u].pb(v),G[v].pb(u);
		}
		rep(i,1,n) a[i]=rd(), hc[i]=0,h[i]=a[i];
		// rep(i,1,n) printf("%d ", a[i]); puts("");
		sort(h+1,h+n+1);
		rep(i,1,n) {
			b[i] = lower_bound(h + 1, h+n+1,a[i]) - h;
			int nb = b[i] + hc[b[i]];
			hc[b[i]]++;
			b[i] = nb;
			I[b[i]] = i;
		}
		ans = n;
		rep(i,1,n) {
			rt = i, dist[i] = dfn=0, dfs(i, 0);
			int flag = k < 0 && k%2 ==0,dd=-k/2;
			if(flag) {
				rep(j,b[i]+1,n) {
					int v = I[j];
					if(!valid[v]) continue;
					int c = T.query(L[v]);
					// if(c > 0) printf("rt=%d, u=%d, c=%d\n", rt, v, c);
					ans = (ans + pow2[c]-1) % P;
					if(valid[v] && dist[v] >= dd) {
						T.add(L[fdd[v]], 1);
						T.add(R[fdd[v]]+1, -1);
						T.add(L[fdd1[v]], -1);
						T.add(R[fdd1[v]]+1, 1);
					}
				}
			}
			if(k==0 || flag)  T.reset();
		}
		ans=(ans+P)%P;
		printf("%d\n", ans);
	}
}
