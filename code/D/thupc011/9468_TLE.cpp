#include <bits/stdc++.h>
using namespace std;
#define rep(i,a,n) for (int i=(a);i<(n);i++)
#define per(i,a,n) for (int i=(n)-1;i>=(a);i--)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second
#define SZ(x) ((int)(x).size())
typedef vector<int> VI;
typedef basic_string<int> BI;
typedef long long ll;
typedef pair<int,int> PII;
typedef double db;
mt19937_64 mrand(1); 
const ll mod=1000000007;
int rnd(int x) { return mrand() % x;}
ll powmod(ll a,ll b) {ll res=1;a%=mod; assert(b>=0); for(;b;b>>=1){if(b&1)res=res*a%mod;a=a*a%mod;}return res;}
ll gcd(ll a,ll b) { return b?gcd(b,a%b):a;}
// head

const int N=4010000;
int rev[(1<<21)+10];
int n,p[N],s[N],pos[N],bs[30],sb[30],sw[6666];
PII mark[(1<<22)+10];
VI sub[6666];
int cnt[32][N];
void read(int &a) {
	cin>>a;
}
void solve() {
	read(n);
	int ans=0;
	rep(i,1,n+1) {
		read(p[i]);
		s[i]=s[i-1]+(p[i]==i);
		pos[p[i]]=i;
	}
	ans=s[n];
	for (int k=2;(1<<k)<=n;k++) {
		for (int i=1;i<(1<<k);i++) {
			rev[i]=(rev[i>>1]/2)+((i%2)<<(k-1));
		}
		rep(i,0,k/2) bs[i]=(1<<(k-1-i))-(1<<i);
		int m=k/2,m2=(k+1)/2;
		rep(i,0,m2) {
			sb[i]=(1<<i);
			if (i<k-1-i) sb[i]+=(1<<(k-1-i));
		}
		VI vs;
		function<void(int,int,int,int)> dfs=[&](int c,int v,int s1,int s2) {
			if (c==m) {
				if (k%2==1) s2|=(1<<c);
				vs.pb(v);
				mark[v+(1<<k)]=mp(s1,s2);
			} else {
				dfs(c+1,v+bs[c],s1^(1<<c),s2);
				dfs(c+1,v-bs[c],s1^(1<<(k-1-c)),s2);
				dfs(c+1,v,s1,s2^(1<<c));
			}
		};
		dfs(0,0,0,0);
		int lo=min(m2/2,5),hi=m2-lo,hm=(1<<m2)-(1<<lo),lm=(1<<lo)-1;
		rep(j,0,(1<<lo)) {
			memset(cnt[j],0,sizeof(int)*(n+1));
		}
		rep(s,0,(1<<m2)) {
			sw[s]=0;
			rep(j,0,m2) if (s&(1<<j)) sw[s]+=sb[j];
		}
		rep(i,1,n+1) {
			int d=pos[i]-i;
			if (d>=(1<<k)||d<=-(1<<k)) continue;
			auto [s1,s2]=mark[d+(1<<k)];
			if (s1==-1) continue;
			int p=i-s1;
			if (p<=0) continue;
			int ls=s2&lm;
			for (auto s:sub[s2&hm]) {
				if (p>sw[s]) cnt[ls][p-sw[s]]+=1;
			}
		}
		per(b,0,lo) {
			rep(s,(1<<b),(1<<(b+1))) {
				rep(i,1,n+1) cnt[s-(1<<b)][i]+=cnt[s][i];
				rep(i,sb[b]+1,n+1) cnt[s-(1<<b)][i-sb[b]]+=cnt[s][i];
			}
		}

		rep(i,1,n+1) if (i+(1<<k)-1<=n) {
			int cc=cnt[0][i];
			int ret=cc+s[n]-(s[i+(1<<k)-1]-s[i-1]);
			ans=max(ans,ret);
		}
		for (auto v:vs) mark[v+(1<<k)]=mp(-1,-1);
	}
	//println(ans);
	cout<<ans<<"\n";
}

int _;
int main() {
ios::sync_with_stdio(false);
cin.tie(nullptr);

	rep(i,0,(1<<22)) mark[i]=mp(-1,-1);
	rep(i,0,(1<<11)) rep(j,0,i+1) if ((i&j)==j) sub[i].pb(j);
	for (read(_);_;_--) {
		solve();
	}
}