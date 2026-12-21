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

const int N=301000;
int n,s[N],ps[N];
char ss[N];
void solve() {
	scanf("%d",&n);
	scanf("%s",ss);
	//puts(ss);
	//puts("cnm");
	rep(i,0,n) s[i]=ss[i]-'0';
	bool val=0;
	if (s[0]==s[1]||s[n-2]==s[n-1]) val=1;
	rep(i,0,n-3) if (s[i]==s[i+1]&&s[i+1]==s[i+2]) val=1;
	if (!val) {
		puts("-1");
		return;
	}
	VI ret;
	if (s[0]!=s[1]&&s[n-2]!=s[n-1]) {
		// 中间段
		int l=-1;
		rep(i,0,n-3) if (s[i]==s[i+1]&&s[i+1]==s[i+2]) {
			l=i;
			break;
		}
		assert(l!=-1);
		if (s[l]==1) {
			ret.pb(l+1);
			s[l]^=1;
			s[l+1]^=1;
			s[l+2]^=1;
		}
		int r=l;
		while (r<n&&s[l]==s[r]) r++;
		--r;
		while (true) {
			auto ext=[&]() {
				while (l>=1&&s[l-1]==0) --l;
				while (r+1<n&&s[r+1]==0) ++r;
			};
			ext();
			if (l==0||r==n-1) break;
			if (l>=3&&s[l-3]==1&&s[l-2]==1&&s[l-1]==1) {
				ret.pb(l-2);
				s[l-3]^=1;
				s[l-2]^=1;
				s[l-1]^=1;
				ext();
			}
			if (r+3<n&&s[r+3]==1&&s[r+2]==1&&s[r+1]==1) {
				ret.pb(r+2);
				s[r+3]^=1;
				s[r+2]^=1;
				s[r+1]^=1;
				ext();
			}

			if (l==0||r==n-1) break;
			if (l>=2&&r+1<=n-1&&s[l-2]==1&&s[l-1]==1&&s[r+1]==1) {
				ret.pb(r-1);
				ret.pb(l-1);
				ret.pb(r);
				s[l-2]^=1; s[l-1]^=1; s[r+1]^=1;
				ext();
			}
			if (l>=1&&r+2<=n-1&&s[r+2]==1&&s[r+1]==1&&s[l-1]==1) {
				ret.pb(l+1);
				ret.pb(r+1);
				ret.pb(l);
				s[r+2]^=1; s[r+1]^=1; s[l-1]^=1;
				ext();
			}
			//printf("cnm %d %d\n",l,r);
			//rep(i,0,n) printf("%d",s[i]); puts("");
			if (l==0||r==n-1) break;
			if (l>=2) {
				ret.pb(l+1);
				ret.pb(l);
				s[l-1]^=1; s[r]^=1;
				--r;
				ext();
			} else {
				ret.pb(r-1);
				ret.pb(r);
				s[l]^=1; s[r+1]^=1;
				++l;
				ext();
			}
			//printf("qqq %d %d\n",l,r);
			//rep(i,0,n) printf("%d",s[i]); puts("");
			if (l==0||r==n-1) break;
			// 0111000110
		}
	}
	auto answer=[&](VI ret) {
		reverse(all(ret));
		printf("%d\n",SZ(ret));
		for (auto x:ret) printf("%d ",x+1);
		puts("");
		assert(SZ(ret)<=n-1);
	};
	if (*max_element(s,s+n)==0) {
		answer(ret);
		return;
	}
	auto gao=[&]() {
		assert(s[0]==s[1]);
		if (s[0]==1) {
			if (s[2]==0) {
				ret.pb(0);
				s[0]^=1; s[1]^=1;
			} else {
				ret.pb(1);
				s[0]^=1; s[1]^=1; s[2]^=1;
			}
		}
		int r=0;
		while (r+1<n&&s[r+1]==0) r++;
		if (r==n-1) return;
		while (true) {
			auto ext=[&]() {
				while (r+1<n&&s[r+1]==0) ++r;
			};
			if (r+3<n&&s[r+1]==1&&s[r+2]==1&&s[r+3]==1) {
				ret.pb(r+2);
				s[r+1]^=1; s[r+2]^=1; s[r+3]^=1;
				ext();
			} else if (r+2<n&&s[r+1]==1&&s[r+2]==1) {
				// 000 110 +3 -2
				if (r>=3) {
					// 11 0 1 110
					ret.pb(1); ret.pb(r); ret.pb(0);
					s[r+1]^=1; s[r+2]^=1; ext();
				} else {
					// 0011 
					ret.pb(0); ret.pb(2); ret.pb(0);
					s[r+1]^=1; s[r+2]^=1; ext();
				}
			} else if (r+1<n&&s[r+1]==1) { // 0010
				ret.pb(r-1); ret.pb(r);
				s[r+1]^=1;
				ext();
			} else {
				rep(i,0,n) printf("%d ",s[i]); printf("%d\n",r);
				assert(false);
			}
			if (r==n-1) break;
		}
		//printf("cnm %d\n",SZ(ret));
	};
	rep(i,0,n) ps[i]=s[i];
	VI pret=ret,cret(n,0);
	if (s[0]==s[1]) {
		gao();
		cret=ret;
		ret=pret;
		rep(i,0,n) s[i]=ps[i];
	}
	if (s[n-2]==s[n-1]) {
		for (auto &x:ret) x=n-1-x; 
		reverse(s,s+n);
		gao();
		for (auto &x:ret) x=n-1-x; 
		if (SZ(ret)<SZ(cret)) cret=ret;
	}
	answer(cret);
}

int _;
int main() {
	for (scanf("%d",&_);_;_--) {
		solve();
	}
}