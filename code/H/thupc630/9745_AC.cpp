#include <bits/stdc++.h>

using namespace std;

int rd() {int x; cin>>x; return x;}

#define int long long
#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define siz(x) (int)x.size()
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define all(x) begin(x),end(x)
#define fil(a,x) memset(a,x,sizeof(a))
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
*/

typedef __int128 i128;
typedef long long LL;
typedef long double LD;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=2e6+10;

int T;
int n;
int a[N];
VI G[N];

int ans;
PII f[N],g[N];
PII chk(PII a,PII b) {return mp(max(a.x,b.x),max(a.y,b.y));}
void dfs(int u,int pa) {
	f[u]=mp(0,0);
	for(int v:G[u]) if(v!=pa) dfs(v,u),f[u]=chk(f[u],f[v]);
	int v=a[u]+f[u].x-f[u].y;
	if(v>=0) f[u].y+=v;
	else f[u].x-=v;
}
void dfs2(int u,int pa,PII h) {
	vector<int> p;
	for(int v:G[u]) if(v!=pa) p.pb(v);
	vector<PII> pre(siz(p)+1,mp(0,0)),suf(siz(p)+1,mp(0,0));
	rep(i,0,siz(p)-1) pre[i+1]=chk(pre[i],f[p[i]]);
	per(i,siz(p)-1,0) suf[i]=chk(suf[i+1],f[p[i]]);
	rep(i,0,siz(p)-1) {
		PII t=chk(h,chk(pre[i],suf[i+1]));
		int v=a[u]+t.x-t.y;
		if(v>=0) t.y+=v;
		else t.x-=v;
		dfs2(p[i],u,t);
	}
	h=chk(h,f[u]);
	ans=min(ans,h.x+h.y);
}

signed main()
{
	ios::sync_with_stdio(0),cin.tie(0);
#ifdef WXQWQ
	freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
#endif

	cin>>T;
	while(T--) {
		cin>>n;
		ans=1e18;
		rep(i,1,n) cin>>a[i];
		rep(i,1,n) G[i].clear();
		for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].pb(v),G[v].pb(u);
		dfs(1,0);
		dfs2(1,0,mp(0,0));
		cout<<ans<<"\n";
	}

	cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n"; 
	return 0;
}
