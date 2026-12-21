#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define debug(x) cout << #x << " = " << x << "\n";
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define ull unsigned long long
#define vall(v) v.begin(), v.end()
#define vsz(v) (int)v.size()
#define ll long long

bool MemoryST;

const int N=2010;
const int mod=1e9+7;

vi e[N];
int sum;
int n,k,a[N],c,p[N],vs[N],fc[N],tp[N][N],vs2[N],f[N]; 

void dfs(int u, int fa, int d, int rt) {
	p[++c]=u;
	if(mkp(a[u],u)>mkp(a[rt],rt)&&a[u]-a[rt]==d+k) {
		tp[u][rt]=tp[rt][u]=1;
		if(k>0||abs(k)%2==1) ++sum;
		else {
			if(c+k/2>=0) {
				vs[p[c+k/2]]++;
				if(k<0) vs2[p[c+k/2+1]]++;
			}
		}
	}
	for(auto v:e[u]) if(v!=fa) dfs(v,u,d+1,rt);
	--c;
}

void DFS(int u, int fa, int s) {
	if(k<0) {
		int rs=1;
		for(auto v:e[u]) if(v!=fa)
			f[v]=rs,
			rs=1ll*rs*(vs2[v]+1)%mod;
		sum=(sum+1ll*(rs+mod-1)*s%mod)%mod;
	} else {
		int rs=fc[vs[u]];
		sum=(sum+1ll*(rs+mod-1)*s%mod)%mod;
	}
	reverse(vall(e[u]));
	int rs=1;
	for(auto v:e[u]) if(v!=fa) {
		if(k<0) {
			DFS(v,u,1ll*rs*f[v]%mod*s%mod);
			rs=1ll*rs*(vs2[v]+1)%mod;
		} else {
			DFS(v,u,1ll*rs*fc[vs[u]]%mod);
		}
	}
}

bool chk(int s) {
	if(s&1) return 0;
	rep(i,1,n) rep(j,i+1,n) if(!tp[i][j]&&((s>>i)&1)&&(((s>>j)&1)))
		return 0;
	return 1;
}

void Mainsolve() {
	cin>>n>>k;
	rep(i,1,n) e[i].clear();
	rep(i,1,n-1) {
		int u,v;cin>>u>>v;
		e[u].pb(v); e[v].pb(u);
	}
	rep(i,1,n) cin>>a[i];
	rep(i,1,n) rep(j,1,n) tp[i][j]=0;
	fc[0]=1;
	rep(i,1,n) fc[i]=2ll*fc[i-1]%mod;
	sum=n;
	rep(i,1,n) {
		rep(p,1,n) vs[p]=vs2[p]=0;
		dfs(i,0,0,i);
		int s=sum;
		DFS(i,0,1);
//		cout<<i<<" "<<sum-s<<"\n\n";
	}
	cout<<sum<<"\n";
//	rep(s,1,(1<<(n+1))-1)
//		sum-=chk(s);
//	cout<<sum<<"\n";
}

bool MemoryED;
int main() {
//	freopen ("ts.in", "r", stdin);
//	freopen (".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

	cerr << fixed << setprecision(6) << (&MemoryST - &MemoryED) / 1024.0 / 1024.0 << "MB\n";

	int T = 1; cin >> T;
	while (T--) Mainsolve();

	cerr << endl << 1e3 * clock() / CLOCKS_PER_SEC << "ms\n";
	return 0;
}